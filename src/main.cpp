#include <WiFi.h>  // 引入Wi-Fi库
#include <WebServer.h>  



// 替换成你的Wi-Fi名称和密码
const char* ssid = "ascenseurDeFret";      // Wi-Fi名称
const char* password = "lcsis5ANDsb";  // Wi-Fi密码
// 创建一个WebServer对象，监听端口80
WebServer server(80);
// HTML网页内容作为字符串
const char* htmlContent = R"rawliteral(<!DOCTYPE html>
<html lang="zh-CN">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Yves se lever</title>
  <style>
    /* 基础样式重置 */
    * {
      margin: 0;
      padding: 0;
      box-sizing: border-box;
      font-family: 'Helvetica Neue', Helvetica, Arial, sans-serif;
    }

    body, html {
      height: 100%;
      overflow: hidden; /* 防止滚动条影响切换效果 */
      background-color: #f4f7f6;
    }

    /* 页面容器通用样式 */
    .page {
      position: absolute;
      width: 100%;
      height: 100%;
      display: flex;
      flex-direction: column;
      justify-content: center;
      align-items: center;
      transition: opacity 0.5s ease;
    }

    /* --- 主页样式 (Page 1) --- */
    #home-page {
      z-index: 1;
      opacity: 1;
    }

    #home-page h1 {
      font-size: 2.5rem;
      color: #2c3e50;
      margin-bottom: 10px;
    }

    #home-page p {
      color: #7f8c8d;
      margin-bottom: 30px;
    }

    .button-group {
      display: flex;
      gap: 15px;
      flex-wrap: wrap;
      justify-content: center;
    }

    .btn {
      padding: 12px 30px;
      font-size: 1rem;
      cursor: pointer;
      border: none;
      border-radius: 5px;
      font-weight: bold;
      transition: transform 0.2s, background-color 0.2s;
      color: white;
    }

    .btn-blue { background-color: #3498db; }
    .btn-green { background-color: #2ecc71; }
    .btn-orange { background-color: #e67e22; }

    .btn:hover {
      transform: scale(1.05);
      filter: brightness(1.1);
    }

    /* --- 唤醒页面样式 (Page 2) --- */
    #wake-page {
      z-index: 0;
      opacity: 0;
      visibility: hidden; /* 初始隐藏 */
      background-color: #ffffff;
    }

    .btn-wake {
      background-color: #ff4d4d; /* 红色按钮 */
      color: white;
      border: none;
      padding: 30px 60px;
      font-size: 2.5rem;
      font-weight: bold;
      border-radius: 15px;
      box-shadow: 0 10px 20px rgba(255, 77, 77, 0.3);
      cursor: pointer;
      transition: all 0.3s cubic-bezier(0.175, 0.885, 0.32, 1.275);
    }

    .btn-wake:active {
      transform: scale(0.9);
    }

    /* 返回按钮样式 */
    .back-link {
      margin-top: 30px;
      color: #bdc3c7;
      text-decoration: none;
      font-size: 0.9rem;
    }

    /* 显示页面的辅助类 */
    .active-page {
      opacity: 1 !important;
      visibility: visible !important;
      z-index: 2 !important;
    }

    /* 显示反馈信息 */
    .response-message {
      margin-top: 20px;
      font-size: 1.2rem;
      color: #27ae60;
      font-weight: bold;
    }
  </style>
</head>
<body>

<div id="home-page" class="page">
  <h1>BIENVENUE</h1>
  <p>Veuillez sélectionner une opération</p>
  <div class="button-group">
    <button class="btn btn-blue" onclick="showWakePage('pbb')">PBB</button>
    <button class="btn btn-green" onclick="showWakePage('pluie_frere')">Pluie frere</button>
    <button class="btn btn-orange" onclick="showWakePage('homme_chine')">l‘homme de la Chine</button>
    <button class="btn btn-blue" onclick="showWakePage('chen_b')">1-CHEN B</button>
  </div>
</div>

<div id="wake-page" class="page">
  <button class="btn-wake" onclick="triggerWake()">唤醒</button>
  <a href="javascript:void(0)" class="back-link" onclick="showHomePage()">← 返回主页</a>
  <div id="response" class="response-message"></div>
</div>

<script>
  // 获取页面元素
  const homePage = document.getElementById('home-page');
  const wakePage = document.getElementById('wake-page');
  const responseDiv = document.getElementById('response');

  let wakeAction = ''; // 存储当前选择的唤醒操作

  // 切换到唤醒页面的函数
  function showWakePage(action) {
    // 保存当前选择的唤醒操作
    wakeAction = action;

    // 显示唤醒页面并隐藏主页
    homePage.classList.remove('active-page');
    homePage.style.opacity = '0';
    homePage.style.visibility = 'hidden';

    wakePage.classList.add('active-page');
  }

  // 点击唤醒按钮后触发的函数
  function triggerWake() {
    if (wakeAction) {
      // 发送请求到后端处理唤醒逻辑
      fetch(`/wake/${wakeAction}`)
        .then(response => response.text())
        .then(data => {
          // 显示后端返回的反馈信息
          responseDiv.textContent = data;
        })
        .catch(error => {
          responseDiv.textContent = "发生错误，请稍后再试。";
        });
    } else {
      responseDiv.textContent = "请选择一个操作！";
    }
  }

  // 切换回主页的函数
  function showHomePage() {
    wakePage.classList.remove('active-page');
    homePage.classList.add('active-page');
    homePage.style.opacity = '1';
    homePage.style.visibility = 'visible';
  }
</script>

</body>
</html>
)rawliteral";



void setup() {
  // 启动串口通信
  Serial.begin(115200);
  // 连接到Wi-Fi
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");

  // 等待连接成功
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting...");
  }

  // 打印ESP32的IP地址
  Serial.println("Connected to WiFi!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // 处理根路径请求
  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", htmlContent);  // 返回HTML网页内容
  });

  // 处理Réveiller回调函数路由
  server.on("/wake/pbb", HTTP_GET, []() {
    // 执行PBB的Réveiller逻辑
    Serial.println("Réveiller: PBB");
    server.send(200, "text/plain", "PBB Réveiller");
  });

  server.on("/wake/pluie_frere", HTTP_GET, []() {
    // 执行Pluie frere的Réveiller逻辑
    Serial.println("Réveiller: Pluie frere");
    server.send(200, "text/plain", "Pluie frere Réveiller");
  });

  server.on("/wake/homme_chine", HTTP_GET, []() {
    // 执行L'homme de la Chine的Réveiller逻辑
    Serial.println("Réveiller: L'homme de la Chine");
    server.send(200, "text/plain", "L'homme de la Chine Réveiller");
  });

  server.on("/wake/chen_b", HTTP_GET, []() {
    // 执行1-CHEN B的Réveiller逻辑
    Serial.println("Réveiller: 1-CHEN B");
    server.send(200, "text/plain", "1-CHEN B Réveiller");
  });

  // 启动Web服务器
  server.begin();
}

void loop() {
  // 处理客户端请求
  server.handleClient();
}
