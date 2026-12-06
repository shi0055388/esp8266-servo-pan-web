/*
 * ESP8266 双舵机云台 · 网页遥控
 * ------------------------------------------------------------
 * 特点：遥控网页直接烧在 Flash 里，板子自己控自己。
 *       烧录后手机/电脑连上同一个 WiFi，浏览器打开板子 IP 就是遥控界面。
 *
 * 接线：
 *   GPIO4（D2）= X 轴（左右）舵机信号
 *   GPIO5（D1）= Y 轴（上下）舵机信号
 *   舵机电源建议外接 5V，GND 与开发板共地
 *   开机两轴自动回到 90°
 *
 * 开发板：NodeMCU 1.0（ESP-12E/ESP-12F 通用）
 * 端口：80
 * 接口：GET /            遥控网页
 *       GET /servo?x=90&y=90  设置角度（0～180）
 *       GET /status      当前角度 JSON
 * ------------------------------------------------------------
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>
#include "web_page.h"          // 遥控网页（存在 Flash 里，不占 RAM）

// ==================== 引脚 ====================
#define PIN_X 4                 // GPIO4 = D2 = X 轴（左右）
#define PIN_Y 5                 // GPIO5 = D1 = Y 轴（上下）

// ==================== WiFi ====================
const char* WIFI_SSID = "你的WiFi名";
const char* WIFI_PASS = "你的WiFi密码";

// 固定 IP：想自动获取就改成 false
#define USE_STATIC_IP true
IPAddress STATIC_IP(192, 168, 1, 93);
IPAddress GATEWAY  (192, 168, 1, 1);
IPAddress SUBNET   (255, 255, 255, 0);

// 连不上 WiFi 时自己开的热点
const char* AP_SSID = "pass";
const char* AP_PASS = "password";

// ==================== 舵机 ====================
Servo servoX, servoY;

int curX = 90, curY = 90;       // 当前角度
int tgtX = 90, tgtY = 90;       // 目标角度

const int STEP_MS = 4;          // 每 4ms 走 1 度 ≈ 250 度/秒
unsigned long lastStep = 0;

ESP8266WebServer server(80);

// ==================== 网页 ====================
void handleRoot() {
  server.send_P(200, PSTR("text/html; charset=utf-8"), INDEX_HTML);
}

// ==================== 设角度 ====================
void handleServo() {
  if (server.hasArg("x")) tgtX = constrain(server.arg("x").toInt(), 0, 180);
  if (server.hasArg("y")) tgtY = constrain(server.arg("y").toInt(), 0, 180);
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "text/plain", "OK");
}

// ==================== 状态 ====================
void handleStatus() {
  String j = "{\"x\":" + String(curX) + ",\"y\":" + String(curY) +
             ",\"tx\":" + String(tgtX) + ",\"ty\":" + String(tgtY) + "}";
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", j);
}

// ==================== 其他路径 ====================
void handleNotFound() {
  if (server.uri() == "/favicon.ico") { server.send(204, "text/plain", ""); return; }
  server.send(404, "text/plain", "not found");
}

// ==================== 启动 ====================
void setup() {
  Serial.begin(115200);
  delay(100);

  // 两轴上电就回 90°
  servoX.attach(PIN_X);
  servoY.attach(PIN_Y);
  servoX.write(90);
  servoY.write(90);
  delay(600);

  Serial.println();
  Serial.println("ESP8266 双舵机云台启动");
  Serial.println("GPIO4 = X 轴（左右）  GPIO5 = Y 轴（上下）  初始 90/90");

  // 连 WiFi
  WiFi.mode(WIFI_STA);
#if USE_STATIC_IP
  WiFi.config(STATIC_IP, GATEWAY, SUBNET);
#endif
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  Serial.print("连接 WiFi");
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) {
    delay(300);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("已连接，浏览器打开：http://");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("没连上，开自己的热点");
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS);
    Serial.print("热点："); Serial.print(AP_SSID);
    Serial.print("   密码："); Serial.println(AP_PASS);
    Serial.print("浏览器打开：http://");
    Serial.println(WiFi.softAPIP());
  }

  // 路由
  server.on("/",        handleRoot);
  server.on("/servo",   handleServo);
  server.on("/status",  handleStatus);
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("网页服务已启动，端口 80");
}

// ==================== 循环 ====================
void loop() {
  server.handleClient();

  // 两轴同时走，不阻塞网络
  if (millis() - lastStep >= STEP_MS) {
    lastStep = millis();
    if (curX != tgtX) {
      curX += (tgtX > curX) ? 1 : -1;
      servoX.write(curX);
    }
    if (curY != tgtY) {
      curY += (tgtY > curY) ? 1 : -1;
      servoY.write(curY);
    }
  }
}
