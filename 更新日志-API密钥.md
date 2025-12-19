# 文心一言API密钥更新 - 变更清单

## ✅ 更新完成

已成功适配百度文心一言新版认证方式（只使用一个API Key）。

---

## 📝 修改文件清单

### 代码文件（3个）

1. **pro/aichat.h**
   - 删除 `m_secretKey` 成员变量
   - 删除 `m_accessToken` 成员变量
   - 删除 `getAccessToken()` 函数声明
   - 删除 `ERNIE_TOKEN_URL` 常量
   - 修改 `setApiKey()` 函数签名：只需一个参数
   - 更新 `ERNIE_CHAT_URL` 为新端点

2. **pro/aichat.cpp**
   - 删除 `getAccessToken()` 整个函数实现（约60行）
   - 简化 `setApiKey()` 函数：只接收一个参数
   - 修改 `sendMessage()` 函数：
     - 移除获取access_token的代码
     - 直接使用 `m_apiKey` 作为 access_token
   - 简化构造函数：只初始化一个密钥

3. **pro/widget_new.cpp**
   - 更新API密钥设置注释
   - 修改函数调用：`setApiKey(一个参数)`

### 文档文件（4个）

4. **项目部署指南.md**
   - 完全重写"1.2 配置百度API密钥"章节
   - 添加新旧版本对比说明
   - 更新获取密钥的步骤
   - 明确标注"只需一个API Key"

5. **README.md**
   - 更新快速开始的密钥配置说明
   - 添加警告提示：新版本只需一个密钥
   - 修改代码示例

6. **项目完成总结.md**
   - 更新"需要用户完成的操作"章节
   - 添加新版本说明

7. **API密钥更新说明.md**（新建）
   - 详细的迁移指南
   - 新旧版本对比表格
   - 获取密钥步骤
   - 故障排查
   - 参考资料

---

## 🔑 新旧对比

### 旧版本（已废弃）
```cpp
// 需要两个密钥
m_apiKey = "your_api_key";
m_secretKey = "your_secret_key";

// 需要先获取临时token
QString token = getAccessToken();  // OAuth 2.0流程

// 使用临时token调用
QString url = ERNIE_CHAT_URL + "?access_token=" + token;
```

### 新版本（当前）
```cpp
// 只需一个密钥
m_apiKey = "your_api_key";

// 直接使用API Key调用
QString url = ERNIE_CHAT_URL + "?access_token=" + m_apiKey;
```

---

## 🎯 用户需要做什么

### 必须操作

1. **获取新版API Key**
   - 访问：https://console.bce.baidu.com/qianfan/
   - 创建应用 → 选择文心一言服务
   - 复制API Key（只有一个密钥）

2. **配置到代码**
   - 打开 `pro/aichat.cpp`
   - 修改第15-16行：`m_apiKey = "粘贴您的API Key";`

3. **编译运行**
   ```bash
   cd pro
   qmake pro.pro
   make
   ```

### 可选操作

- 如需更换AI模型，修改 `pro/aichat.h:32`
- 可选模型：`ernie-4.0-8k`, `ernie-3.5-8k`, `ernie-lite-8k`

---

## 💡 技术要点

### 简化的认证流程

**旧流程**：
```
1. 使用 API Key + Secret Key
2. 调用 OAuth 2.0 端点获取临时 access_token（30天有效）
3. 使用 access_token 调用AI接口
4. Token过期后需要重新获取
```

**新流程**：
```
1. 获取 API Key
2. 直接使用 API Key 作为 access_token 调用AI接口
3. 无需管理Token过期
```

### 优势
- ✅ 更简单：减少一次网络请求
- ✅ 更快：无需等待获取token
- ✅ 更可靠：无Token过期问题
- ✅ 代码更少：减少约60行代码

---

## ⚠️ 重要提醒

1. **语音识别未变更**
   - `pro/httppost.h` 中的语音识别API仍使用 `client_id + client_secret`
   - 无需修改语音识别部分

2. **代码兼容性**
   - 如果您之前修改了 `widget.cpp`，需要同步更新API调用
   - 将 `setApiKey(key, secret)` 改为 `setApiKey(key)`

3. **调试建议**
   - 在 `aichat.cpp` 中添加 `qDebug()` 查看API响应
   - 检查控制台输出的错误信息

---

## 📄 相关文档

- [API密钥更新说明.md](API密钥更新说明.md) - 详细迁移指南
- [项目部署指南.md](项目部署指南.md) - 完整部署步骤
- [README.md](README.md) - 快速开始
- [通信协议.md](通信协议.md) - 串口通信协议

---

## ✨ 更新完成

所有代码和文档已更新完毕，可以直接使用新版API密钥！

如有问题，请查阅 [API密钥更新说明.md](API密钥更新说明.md)
