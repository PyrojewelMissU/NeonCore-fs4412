# 答辩文档 - AI部署调用负责人

## 个人职责
负责百度AI API集成，包括**语音识别API**和**文心一言对话API**的部署与调用

---

## 一、核心功能模块

### 1.1 AI聊天模块（文心一言）

#### 关键文件
- **[pro/aichat.h](pro/aichat.h)** - AI聊天接口定义
- **[pro/aichat.cpp](pro/aichat.cpp)** - AI聊天实现代码

#### 核心代码定位

**文件：aichat.h 第7-13行 - API配置常量**
```cpp
const QString BAIDU_TOKEN_URL = "https://aip.baidubce.com/oauth/2.0/token";
const QString ERNIE_CHAT_URL = "https://aip.baidubce.com/rpc/2.0/ai_custom/v1/wenxinworkshop/chat/completions_pro";
const QString BAIDU_API_KEY = "你的API_KEY";
const QString BAIDU_SECRET_KEY = "你的SECRET_KEY";
```

**文件：aichat.cpp 第23-57行 - OAuth Token获取**
```cpp
QString AIChat::getAccessToken() {
    // Token缓存机制（第26-28行）
    if (!m_accessToken.isEmpty()) {
        return m_accessToken;
    }

    // 构建OAuth请求URL（第31-34行）
    QString url = QString("%1?grant_type=client_credentials&client_id=%2&client_secret=%3")
                      .arg(BAIDU_TOKEN_URL)
                      .arg(BAIDU_API_KEY)
                      .arg(BAIDU_SECRET_KEY);

    // 发送请求并解析Token（第48-52行）
    QJsonDocument doc = QJsonDocument::fromJson(replyData);
    m_accessToken = doc.object().value("access_token").toString();
    return m_accessToken;
}
```

**文件：aichat.cpp 第59-150行 - AI对话核心实现**
```cpp
QString AIChat::sendMessage(const QString &userMessage) {
    // 1. 获取access_token（第62-65行）
    QString accessToken = getAccessToken();

    // 2. 添加用户消息到历史（第67-71行）
    ChatMessage userMsg;
    userMsg.role = "user";
    userMsg.content = userMessage;
    m_chatHistory.append(userMsg);

    // 3. 对话上下文管理（第81-87行）
    // 保留最近10轮对话（20条消息）
    int startIndex = qMax(0, m_chatHistory.size() - 20);
    for (int i = startIndex; i < m_chatHistory.size(); i++) {
        QJsonObject msg;
        msg["role"] = m_chatHistory[i].role;
        msg["content"] = m_chatHistory[i].content;
        messages.append(msg);
    }

    // 4. 设置模型参数（第89-91行）
    requestJson["temperature"] = 0.7;  // 控制创造性
    requestJson["top_p"] = 0.9;

    // 5. 错误处理与Token过期重试（第118-129行）
    if (replyObj.contains("error_code")) {
        int errorCode = replyObj.value("error_code").toInt();
        if (errorCode == 110 || errorCode == 111) {
            m_accessToken.clear();  // 清空过期Token
        }
        return QString("错误[%1]: %2").arg(errorCode).arg(errorMsg);
    }

    // 6. 提取AI回复并添加到历史（第139-143行）
    ChatMessage aiMsg;
    aiMsg.role = "assistant";
    aiMsg.content = aiResponse;
    m_chatHistory.append(aiMsg);

    return aiResponse;
}
```

---

### 1.2 语音识别模块（百度语音API）

#### 关键文件
- **[pro/httppost.h](pro/httppost.h)** - HTTP请求接口定义
- **[pro/httppost.cpp](pro/httppost.cpp)** - 语音识别实现

#### 核心代码定位

**文件：httppost.h 第14-17行 - 语音API配置**
```cpp
QString baiduTokenUrl = "https://aip.baidubce.com/oauth/2.0/token";
QString client_id = "1YgEuaPQjPzcqa08tYmktEFZ";
QString client_secret = "Lzraz9JTwp8IYn6j1x5nn6GHCPynajsv";
QString baiduSpeechurl = "https://vop.baidu.com/server_api";
```

**文件：httppost.cpp - speechRecognize函数**
```cpp
QString speechRecognize(QString cuid, QString speechBase64, int len) {
    // 1. 获取access_token
    QString token = getAccessToken();

    // 2. 构建JSON请求体
    QJsonObject json;
    json["format"] = "pcm";
    json["rate"] = 16000;
    json["channel"] = 1;
    json["cuid"] = cuid;
    json["token"] = token;
    json["speech"] = speechBase64;  // Base64编码的音频
    json["len"] = len;

    // 3. 发送POST请求
    QString result = postMSG(baiduSpeechurl, json.toJson());
    return result;
}
```

---

### 1.3 主界面集成调用

#### 关键文件
- **[pro/widget.cpp](pro/widget.cpp)** - 主窗口控制器

#### 核心代码定位

**初始化（widget.cpp 第36-38行）**
```cpp
paudio = new audiocapture(this);  // 音频采集对象
myhttp = new httppost(this);      // HTTP请求对象
aichat = new AIChat(this);        // AI聊天对象
```

**AI聊天按钮槽函数（widget.cpp 第133-150行）**
```cpp
void Widget::on_btn_ai_send_clicked() {
    QString userInput = ui->lineEdit_ai_input->text().trimmed();
    if (userInput.isEmpty()) return;

    // 显示用户消息（品红色）
    ui->textEdit_ai_chat->append("<b style='color:#ff00ff;'>你：</b>" + userInput);
    ui->lineEdit_ai_input->clear();

    // 核心调用：发送给AI并获取回复
    QString aiResponse = aichat->sendMessage(userInput);

    // 显示AI回复（青色）
    ui->textEdit_ai_chat->append("<b style='color:#00ffff;'>AI：</b>" + aiResponse);
}
```

**语音识别完整流程（widget.cpp 第94-129行）**
```cpp
// 按下按钮开始录音
void Widget::on_PB_audio_Sel_pressed() {
    ui->PB_audio_Sel->setText("松开结束");
    paudio->startCapture("F://1.pcm");  // 开始录音
}

// 松开按钮处理识别
void Widget::on_PB_audio_Sel_released() {
    ui->PB_audio_Sel->setText("按下录音");
    paudio->stopCapture();  // 停止录音

    // 1. 打开PCM文件
    QFile file("F://1.pcm");
    file.open(QIODevice::ReadOnly);

    // 2. 读取音频数据
    QByteArray pcmData = file.readAll();

    // 3. Base64编码
    QString speechBase64 = pcmData.toBase64();
    int len = pcmData.size();

    // 4. 调用百度语音识别API
    QString result = myhttp->speechRecognize(
        "FDpBlcgaAt3sBGuPEb8Qk92D8vnkJwII",
        speechBase64,
        len
    );

    // 5. 解析JSON响应
    QJsonDocument doc = QJsonDocument::fromJson(result.toUtf8());
    QJsonObject obj = doc.object();
    QJsonArray array = obj["result"].toArray();
    QString res = array.at(0).toString();

    // 6. 显示识别结果
    ui->textEdit->append(res);
}
```

---

## 二、技术原理详解

### 2.1 OAuth 2.0认证流程

```
客户端应用
    ↓
    发送 GET 请求（携带client_id和client_secret）
    ↓
百度授权服务器
    ↓
    验证凭证并返回 access_token
    ↓
客户端缓存Token
    ↓
    使用Token访问API（有效期30天）
```

**代码实现关键点**：
- **Token缓存**：避免每次请求都获取新Token（aichat.cpp:26-28）
- **过期检测**：错误码110/111自动清空缓存（aichat.cpp:123-125）
- **同步阻塞**：使用QEventLoop等待响应（aichat.cpp:177-179）

### 2.2 对话上下文维护

**数据结构**：
```cpp
struct ChatMessage {
    QString role;     // "user" 或 "assistant"
    QString content;  // 消息内容
};
QList<ChatMessage> m_chatHistory;  // 历史记录
```

**上下文裁剪策略**：
- 保留最近20条消息（10轮对话）
- 超出部分自动丢弃最旧消息
- 用户可手动清空历史

**为什么保留10轮？**
- 平衡上下文连贯性和API成本
- 避免请求体过大导致超时
- 符合大部分对话场景需求

### 2.3 API请求参数说明

#### 文心一言API参数

| 参数 | 值 | 作用 |
|------|----|----|
| messages | JSON数组 | 对话历史（role+content） |
| temperature | 0.7 | 控制回复随机性（0-1，越大越随机） |
| top_p | 0.9 | 核采样参数（保留概率质量前90%的token） |
| access_token | OAuth令牌 | 身份认证 |

#### 语音识别API参数

| 参数 | 值 | 说明 |
|------|----|----|
| format | "pcm" | 音频格式 |
| rate | 16000 | 采样率（Hz） |
| channel | 1 | 声道数（单声道） |
| cuid | 设备ID | 用户唯一标识 |
| token | OAuth令牌 | 身份认证 |
| speech | Base64字符串 | 编码后的音频数据 |
| len | 字节数 | 原始音频长度 |

### 2.4 Base64编码原理

**作用**：将二进制数据转换为可传输的ASCII文本

**编码过程**：
1. 每3个字节（24位）分为4组，每组6位
2. 每组6位对应Base64字符表中的一个字符
3. 不足3字节用0填充，末尾用'='表示填充

**Qt实现**：
```cpp
QByteArray binaryData = file.readAll();
QString base64String = binaryData.toBase64();
```

**数据膨胀率**：Base64编码后大小约为原始数据的133%

---

## 三、答辩演示流程

### 3.1 AI对话演示

**步骤**：
1. 打开应用，切换到"AI聊天"标签页
2. 输入测试问题："请介绍一下嵌入式系统的特点"
3. 点击发送，等待AI回复
4. 继续追问："那Qt框架有什么优势？"
5. 展示上下文保持能力（AI能理解前面提到的嵌入式系统）
6. 点击"清空"按钮，对话历史清空

**讲解要点**：
- 指出代码中的`sendMessage()`调用位置（widget.cpp:145）
- 说明品红色和青色的颜色区分（用户/AI）
- 解释为什么回复需要1-3秒（网络请求+AI推理）

### 3.2 语音识别演示

**步骤**：
1. 切换到"语音识别"标签页
2. 按住"按下录音"按钮
3. 清晰说话："今天天气怎么样"
4. 松开按钮，等待识别结果
5. 识别文本显示在下方文本框
6. 打开F盘查看生成的`1.pcm`文件（约160KB/5秒）

**讲解要点**：
- 展示PCM文件（可用Audacity打开播放）
- 说明Base64编码的必要性（widget.cpp:118）
- 解释JSON解析过程（widget.cpp:123-128）

### 3.3 错误处理演示

**模拟场景**：
1. 断开网络连接
2. 尝试发送AI消息
3. 展示错误提示："错误：AI服务请求失败，请检查网络连接"
4. 恢复网络，再次发送，自动恢复正常

---

## 四、技术难点与解决方案

### 4.1 难点1：Token过期处理

**问题**：百度API的access_token有效期30天，过期后请求失败

**解决方案**（aichat.cpp:118-129）：
```cpp
if (replyObj.contains("error_code")) {
    int errorCode = replyObj.value("error_code").toInt();
    // Token过期的错误码
    if (errorCode == 110 || errorCode == 111) {
        m_accessToken.clear();  // 清空缓存
        // 下次请求会自动重新获取
    }
}
```

### 4.2 难点2：对话上下文管理

**问题**：如何让AI记住前面的对话内容？

**解决方案**（aichat.cpp:81-87）：
- 使用`QList<ChatMessage>`存储所有消息
- 每次请求发送最近20条消息
- 自动裁剪旧消息避免请求体过大

### 4.3 难点3：同步阻塞请求

**问题**：HTTP请求是异步的，如何等待响应后再继续？

**解决方案**（aichat.cpp:177-179）：
```cpp
QEventLoop loop;
connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
loop.exec();  // 阻塞等待finished信号
```

**优点**：代码逻辑简单，顺序执行
**缺点**：阻塞UI线程，请求期间界面无响应

### 4.4 难点4：PCM音频格式

**问题**：如何采集符合百度API要求的音频？

**解决方案**（audiocapture.cpp）：
```cpp
QAudioFormat format;
format.setSampleRate(16000);      // 16kHz采样率
format.setChannelCount(1);        // 单声道
format.setSampleSize(16);         // 16-bit采样
format.setCodec("audio/pcm");     // PCM编码
```

**数据大小计算**：
- 每秒数据 = 16000采样/秒 × 16位/采样 × 1声道 ÷ 8 = 32000字节/秒
- 录音5秒 = 160KB

---

## 五、可能的提问及回答

### Q1：为什么使用同步请求而不是异步？

**A**：因为AI对话和语音识别都需要立即返回结果显示给用户，同步方式代码更简洁直观。但这会导致请求期间界面无响应。

**改进方案**：使用异步请求+信号槽机制：
```cpp
connect(reply, &QNetworkReply::finished, this, [this, reply]() {
    QString response = reply->readAll();
    emit aiResponseReceived(response);  // 发射信号
});
```

### Q2：API密钥硬编码在代码中是否安全？

**A**：这是演示项目的简化处理，不安全。生产环境应该：
1. 将密钥存储在环境变量中
2. 使用加密配置文件
3. 实现密钥轮换机制
4. 添加API调用频率限制

### Q3：如何处理长时间请求导致的超时？

**A**：可以设置网络请求超时：
```cpp
request.setTransferTimeout(10000);  // 10秒超时
```
并在超时后提示用户重试。

### Q4：能否支持多轮对话的导出和导入？

**A**：可以通过序列化`m_chatHistory`实现：
```cpp
// 导出
QJsonArray array;
for (const ChatMessage &msg : m_chatHistory) {
    QJsonObject obj;
    obj["role"] = msg.role;
    obj["content"] = msg.content;
    array.append(obj);
}
QFile file("chat_history.json");
file.open(QIODevice::WriteOnly);
file.write(QJsonDocument(array).toJson());

// 导入
// 读取JSON文件并还原到m_chatHistory
```

### Q5：语音识别准确率不高怎么办？

**A**：提升准确率的方法：
1. 减少环境噪音
2. 调整麦克风增益
3. 清晰发音，避免方言
4. 使用更高质量的音频设备
5. 考虑使用百度的高级语音识别模型

### Q6：为什么不使用WebSocket实现实时语音识别？

**A**：实时语音识别（边说边显示）需要使用百度的WebSocket API，技术复杂度更高：
- 需要维护长连接
- 需要音频流分片传输
- 需要处理中间结果和最终结果

本项目采用短语音识别API更适合演示场景。

---

## 六、代码优化建议

### 6.1 异步化改进

**当前代码**（同步阻塞）：
```cpp
QString aiResponse = aichat->sendMessage(userInput);
ui->textEdit_ai_chat->append(aiResponse);
```

**改进方案**（异步非阻塞）：
```cpp
// aichat.h中添加信号
signals:
    void responseReceived(QString response);

// widget.cpp中连接信号
connect(aichat, &AIChat::responseReceived, this, [this](QString response) {
    ui->textEdit_ai_chat->append(response);
});

// 发送消息时不等待返回
aichat->sendMessageAsync(userInput);
```

### 6.2 配置文件化

**创建config.json**：
```json
{
  "baidu": {
    "api_key": "你的API_KEY",
    "secret_key": "你的SECRET_KEY",
    "token_url": "https://aip.baidubce.com/oauth/2.0/token"
  }
}
```

**加载配置**：
```cpp
QFile file("config.json");
file.open(QIODevice::ReadOnly);
QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
QString apiKey = doc.object()["baidu"].toObject()["api_key"].toString();
```

### 6.3 日志记录

**添加日志功能**：
```cpp
void logMessage(QString level, QString message) {
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    QString logEntry = QString("[%1] [%2] %3").arg(timestamp, level, message);

    // 写入日志文件
    QFile logFile("app.log");
    logFile.open(QIODevice::Append);
    logFile.write(logEntry.toUtf8() + "\n");
}
```

---

## 七、答辩总结

### 核心贡献
1. 成功集成百度文心一言API，实现流畅的AI对话功能
2. 实现语音识别功能，支持语音输入转文字
3. 设计对话上下文管理机制，支持多轮对话
4. 实现完善的错误处理和Token自动刷新

### 技术亮点
- OAuth 2.0认证流程的完整实现
- 对话历史的智能裁剪策略
- PCM音频采集和Base64编码
- 同步阻塞请求的QEventLoop实现

### 学到的技能
- Qt网络编程（QNetworkAccessManager）
- JSON数据解析（QJsonDocument）
- Qt音频框架（QAudioInput）
- RESTful API调用规范

---

**文档版本**：1.0
**最后更新**：2025-12-19
**负责人**：AI部署调用负责人
