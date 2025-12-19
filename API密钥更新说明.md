# 文心一言 API 密钥更新说明

## 📢 重要变更

百度文心一言 / 千帆大模型平台已从传统的 **"API Key + Secret Key"** 双密钥认证方式，**统一改为只使用一个 API Key** 的认证方式。

---

## ✅ 已更新内容

### 代码更新

#### 1. aichat.h
```cpp
// 旧版本（已废弃）
void setApiKey(const QString &apiKey, const QString &secretKey);
QString m_apiKey;
QString m_secretKey;
QString m_accessToken;
QString getAccessToken();

// 新版本（当前）
void setApiKey(const QString &apiKey);  // 只需一个参数
QString m_apiKey;                       // 只保留一个密钥
```

#### 2. aichat.cpp
- ✅ 移除了 `getAccessToken()` 函数（不再需要获取临时token）
- ✅ 移除了 Secret Key 相关代码
- ✅ 直接在 URL 中使用 API Key：`?access_token=your_api_key`
- ✅ API 端点更新为：`https://aip.baidubce.com/rpc/2.0/ai_custom/v1/wenxinworkshop/chat/ernie-4.0-turbo-8k`

#### 3. widget_new.cpp
```cpp
// 旧版本
aichat->setApiKey("your_api_key", "your_secret_key");

// 新版本
aichat->setApiKey("your_api_key");  // 只需一个参数
```

### 文档更新

- ✅ [项目部署指南.md](项目部署指南.md) - 更新密钥配置说明
- ✅ [README.md](README.md) - 更新快速开始指南
- ✅ [项目完成总结.md](项目完成总结.md) - 更新操作说明

---

## 🔑 如何获取新版 API Key

### 步骤 1：访问千帆平台
前往 [百度智能云千帆大模型平台](https://console.bce.baidu.com/qianfan/)

### 步骤 2：创建应用
1. 点击「应用接入」或「应用管理」
2. 点击「创建应用」
3. 填写应用名称和描述
4. 选择需要的服务：**文心一言**（ERNIE）

### 步骤 3：获取 API Key
创建成功后，在应用详情页面可以看到：
- **API Key**（这就是您需要的唯一密钥）
- ~~不再显示 Secret Key~~

### 步骤 4：配置到代码
打开 `pro/aichat.cpp`，修改第15-16行：
```cpp
AIChat::AIChat(QObject *parent)
    : QObject(parent)
{
    m_apiKey = "粘贴您的API Key到这里";
}
```

或在 `pro/widget_new.cpp` 中动态设置：
```cpp
aichat->setApiKey("粘贴您的API Key到这里");
```

---

## 🔍 新旧版本对比

| 项目 | 旧版本（已废弃） | 新版本（当前） |
|------|----------------|---------------|
| **密钥数量** | 2个（API Key + Secret Key） | 1个（API Key） |
| **认证方式** | 先用双密钥获取临时access_token，再使用 | 直接使用API Key作为access_token |
| **认证端点** | `https://aip.baidubce.com/oauth/2.0/token` | 无需额外认证端点 |
| **调用端点** | `chat/completions` | `chat/ernie-4.0-turbo-8k` |
| **URL格式** | `URL?access_token=临时token` | `URL?access_token=API_Key` |
| **Token过期** | 30天过期，需要重新获取 | 无过期，长期有效 |

---

## ⚠️ 注意事项

### 1. 语音识别未变更
百度语音识别API仍然使用 **client_id + client_secret** 双密钥方式，无需修改：
```cpp
// pro/httppost.h - 保持不变
const QString client_id = "your_client_id";
const QString client_secret = "your_client_secret";
```

### 2. 旧密钥是否可用？
- 如果您之前已有 API Key + Secret Key，**旧的认证方式仍可用**
- 但建议迁移到新版本，更简单高效

### 3. API模型选择
新版本代码中使用的是 `ernie-4.0-turbo-8k` 模型，您可以根据需要修改为其他模型：
- `ernie-4.0-8k` - 文心4.0标准版
- `ernie-3.5-8k` - 文心3.5标准版
- `ernie-lite-8k` - 文心Lite轻量版

修改位置：`pro/aichat.h` 第32行
```cpp
const QString ERNIE_CHAT_URL = "https://aip.baidubce.com/rpc/2.0/ai_custom/v1/wenxinworkshop/chat/模型名称";
```

---

## 🐛 故障排查

### 问题1：API返回"invalid_client"错误
**原因**：API Key无效或未正确配置

**解决**：
1. 检查是否正确复制了完整的API Key（无多余空格）
2. 确认应用已启用文心一言服务
3. 确认API Key未被删除或禁用

### 问题2：API返回"access limit"错误
**原因**：超出调用限制（免费版每分钟有限额）

**解决**：
1. 等待一段时间后重试
2. 升级到付费版获得更高限额

### 问题3：返回"no permission"错误
**原因**：API Key对应的应用未开通文心一言服务

**解决**：
1. 登录千帆平台
2. 在应用管理中为该应用开通文心一言服务权限

---

## 📚 参考资料

- [百度千帆大模型平台文档](https://cloud.baidu.com/doc/WENXINWORKSHOP/index.html)
- [文心一言API快速入门](https://cloud.baidu.com/doc/WENXINWORKSHOP/s/jlil56u11)
- [API接口调用规范](https://cloud.baidu.com/doc/WENXINWORKSHOP/s/Nlks5zkzu)

---

## ✨ 更新日期

**2025年** - 适配百度千帆大模型平台最新认证方式

如有问题，请参考项目文档或百度千帆官方文档。
