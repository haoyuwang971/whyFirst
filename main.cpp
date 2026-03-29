#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iomanip>

// JSON值类型枚举
enum class JsonType {
    Null,
    Boolean,
    Number,
    String,
    Array,
    Object
};

// JSON值类
class JsonValue {
public:
    JsonType type;
    
    // 存储不同类型的值
    bool boolValue;
    double numberValue;
    std::string stringValue;
    std::vector<JsonValue> arrayValue;
    std::map<std::string, JsonValue> objectValue;
    
    // 构造函数
    JsonValue() : type(JsonType::Null) {}
    JsonValue(bool b) : type(JsonType::Boolean), boolValue(b) {}
    JsonValue(double n) : type(JsonType::Number), numberValue(n) {}
    JsonValue(const std::string& s) : type(JsonType::String), stringValue(s) {}
    JsonValue(const std::vector<JsonValue>& arr) : type(JsonType::Array), arrayValue(arr) {}
    JsonValue(const std::map<std::string, JsonValue>& obj) : type(JsonType::Object), objectValue(obj) {}
    
    // 获取类型字符串
    std::string getTypeString() const {
        switch(type) {
            case JsonType::Null: return "Null";
            case JsonType::Boolean: return "Boolean";
            case JsonType::Number: return "Number";
            case JsonType::String: return "String";
            case JsonType::Array: return "Array";
            case JsonType::Object: return "Object";
            default: return "Unknown";
        }
    }
    
    // 检查类型
    bool isNull() const { return type == JsonType::Null; }
    bool isBoolean() const { return type == JsonType::Boolean; }
    bool isNumber() const { return type == JsonType::Number; }
    bool isString() const { return type == JsonType::String; }
    bool isArray() const { return type == JsonType::Array; }
    bool isObject() const { return type == JsonType::Object; }
    
    // 获取值
    bool getBool() const { return boolValue; }
    double getNumber() const { return numberValue; }
    std::string getString() const { return stringValue; }
    const std::vector<JsonValue>& getArray() const { return arrayValue; }
    const std::map<std::string, JsonValue>& getObject() const { return objectValue; }
    
    // 获取数组大小
    size_t size() const {
        if (type == JsonType::Array) {
            return arrayValue.size();
        }
        return 0;
    }
    
    // 获取对象键值
    bool hasKey(const std::string& key) const {
        if (type == JsonType::Object) {
            return objectValue.find(key) != objectValue.end();
        }
        return false;
    }
    
    JsonValue& operator[](const std::string& key) {
        return objectValue[key];
    }
    
    const JsonValue& operator[](const std::string& key) const {
        static JsonValue nullValue;
        auto it = objectValue.find(key);
        if (it != objectValue.end()) {
            return it->second;
        }
        return nullValue;
    }
    
    JsonValue& operator[](size_t index) {
        return arrayValue[index];
    }
    
    const JsonValue& operator[](size_t index) const {
        static JsonValue nullValue;
        if (index < arrayValue.size()) {
            return arrayValue[index];
        }
        return nullValue;
    }
};

// JSON解析器类
class JsonParser {
private:
    std::string jsonStr;
    size_t pos;
    
    // 跳过空白字符
    void skipWhitespace() {
        while (pos < jsonStr.size() && std::isspace(jsonStr[pos])) {
            pos++;
        }
    }
    
    // 解析字符串
    std::string parseString() {
        std::string result;
        pos++; // 跳过开始的引号
        
        while (pos < jsonStr.size() && jsonStr[pos] != '"') {
            if (jsonStr[pos] == '\\') {
                pos++;
                if (pos < jsonStr.size()) {
                    switch(jsonStr[pos]) {
                        case '"': result += '"'; break;
                        case '\\': result += '\\'; break;
                        case '/': result += '/'; break;
                        case 'b': result += '\b'; break;
                        case 'f': result += '\f'; break;
                        case 'n': result += '\n'; break;
                        case 'r': result += '\r'; break;
                        case 't': result += '\t'; break;
                        default: result += jsonStr[pos]; break;
                    }
                }
            } else {
                result += jsonStr[pos];
            }
            pos++;
        }
        
        if (pos < jsonStr.size() && jsonStr[pos] == '"') {
            pos++; // 跳过结束的引号
        }
        
        return result;
    }
    
    // 解析数字
    JsonValue parseNumber() {
        size_t start = pos;
        
        // 解析整数部分
        if (jsonStr[pos] == '-') pos++;
        while (pos < jsonStr.size() && std::isdigit(jsonStr[pos])) pos++;
        
        // 解析小数部分
        if (pos < jsonStr.size() && jsonStr[pos] == '.') {
            pos++;
            while (pos < jsonStr.size() && std::isdigit(jsonStr[pos])) pos++;
        }
        
        // 解析指数部分
        if (pos < jsonStr.size() && (jsonStr[pos] == 'e' || jsonStr[pos] == 'E')) {
            pos++;
            if (pos < jsonStr.size() && (jsonStr[pos] == '+' || jsonStr[pos] == '-')) pos++;
            while (pos < jsonStr.size() && std::isdigit(jsonStr[pos])) pos++;
        }
        
        std::string numStr = jsonStr.substr(start, pos - start);
        return JsonValue(std::stod(numStr));
    }
    
    // 解析数组
    JsonValue parseArray() {
        std::vector<JsonValue> array;
        pos++; // 跳过'['
        
        skipWhitespace();
        
        if (jsonStr[pos] == ']') {
            pos++; // 空数组
            return JsonValue(array);
        }
        
        while (pos < jsonStr.size()) {
            array.push_back(parseValue());
            
            skipWhitespace();
            
            if (pos < jsonStr.size() && jsonStr[pos] == ',') {
                pos++;
                skipWhitespace();
            } else if (pos < jsonStr.size() && jsonStr[pos] == ']') {
                pos++;
                break;
            }
        }
        
        return JsonValue(array);
    }
    
    // 解析对象
    JsonValue parseObject() {
        std::map<std::string, JsonValue> object;
        pos++; // 跳过'{'
        
        skipWhitespace();
        
        if (jsonStr[pos] == '}') {
            pos++; // 空对象
            return JsonValue(object);
        }
        
        while (pos < jsonStr.size()) {
            skipWhitespace();
            
            // 解析键
            if (jsonStr[pos] != '"') {
                throw std::runtime_error("Expected string key");
            }
            std::string key = parseString();
            
            skipWhitespace();
            
            // 解析冒号
            if (pos >= jsonStr.size() || jsonStr[pos] != ':') {
                throw std::runtime_error("Expected colon");
            }
            pos++;
            
            skipWhitespace();
            
            // 解析值
            JsonValue value = parseValue();
            object[key] = value;
            
            skipWhitespace();
            
            // 解析逗号或结束符
            if (pos < jsonStr.size() && jsonStr[pos] == ',') {
                pos++;
                skipWhitespace();
            } else if (pos < jsonStr.size() && jsonStr[pos] == '}') {
                pos++;
                break;
            }
        }
        
        return JsonValue(object);
    }
    
    // 解析值
    JsonValue parseValue() {
        skipWhitespace();
        
        if (pos >= jsonStr.size()) {
            throw std::runtime_error("Unexpected end of JSON");
        }
        
        char c = jsonStr[pos];
        
        if (c == '"') {
            return JsonValue(parseString());
        } else if (c == '-' || (c >= '0' && c <= '9')) {
            return parseNumber();
        } else if (c == '[') {
            return parseArray();
        } else if (c == '{') {
            return parseObject();
        } else if (c == 't' && jsonStr.substr(pos, 4) == "true") {
            pos += 4;
            return JsonValue(true);
        } else if (c == 'f' && jsonStr.substr(pos, 5) == "false") {
            pos += 5;
            return JsonValue(false);
        } else if (c == 'n' && jsonStr.substr(pos, 4) == "null") {
            pos += 4;
            return JsonValue();
        } else {
            throw std::runtime_error("Unexpected character");
        }
    }
    
public:
    JsonParser(const std::string& json) : jsonStr(json), pos(0) {}
    
    JsonValue parse() {
        skipWhitespace();
        return parseValue();
    }
};

// 打印JSON值的辅助函数
void printJsonValue(const JsonValue& value, int indent = 0) {
    std::string indentStr(indent, ' ');
    
    if (value.isNull()) {
        std::cout << indentStr << "null";
    } else if (value.isBoolean()) {
        std::cout << indentStr << (value.getBool() ? "true" : "false");
    } else if (value.isNumber()) {
        std::cout << indentStr << value.getNumber();
    } else if (value.isString()) {
        std::cout << indentStr << "\"" << value.getString() << "\"";
    } else if (value.isArray()) {
        const auto& array = value.getArray();
        std::cout << indentStr << "[\n";
        for (size_t i = 0; i < array.size(); i++) {
            printJsonValue(array[i], indent + 2);
            if (i < array.size() - 1) std::cout << ",";
            std::cout << "\n";
        }
        std::cout << indentStr << "]";
    } else if (value.isObject()) {
        const auto& object = value.getObject();
        std::cout << indentStr << "{\n";
        size_t i = 0;
        for (const auto& pair : object) {
            std::cout << indentStr << "  \"" << pair.first << "\": ";
            printJsonValue(pair.second, indent + 2);
            if (++i < object.size()) std::cout << ",";
            std::cout << "\n";
        }
        std::cout << indentStr << "}";
    }
}

// 分析GoRules JSON结构的函数
void analyzeGoRulesJson(const JsonValue& json) {
    std::cout << "=== GoRules JSON 结构分析 ===\n\n";
    
    // 分析节点
    if (json.hasKey("nodes") && json["nodes"].isArray()) {
        std::cout << "节点 (输入/输出):\n";
        const auto& nodes = json["nodes"].getArray();
        std::cout << "  总数: " << nodes.size() << " 个节点\n";
        
        for (size_t i = 0; i < nodes.size(); i++) {
            const auto& node = nodes[i];
            if (node.isObject()) {
                std::string type = node.hasKey("type") && node["type"].isString() 
                    ? node["type"].getString() : "未知类型";
                std::string name = node.hasKey("name") && node["name"].isString()
                    ? node["name"].getString() : "未命名";
                std::string id = node.hasKey("id") && node["id"].isString()
                    ? node["id"].getString() : "无ID";
                
                std::cout << "  " << (i + 1) << ". " << type << ": " << name 
                          << " (ID: " << id << ")\n";
            }
        }
        std::cout << "\n";
    }
    
    // 分析边
    if (json.hasKey("edges") && json["edges"].isArray()) {
        std::cout << "连接边:\n";
        const auto& edges = json["edges"].getArray();
        std::cout << "  总数: " << edges.size() << " 条边\n";
        
        for (size_t i = 0; i < edges.size(); i++) {
            const auto& edge = edges[i];
            if (edge.isObject()) {
                std::string sourceId = edge.hasKey("sourceId") && edge["sourceId"].isString()
                    ? edge["sourceId"].getString() : "未知源";
                std::string targetId = edge.hasKey("targetId") && edge["targetId"].isString()
                    ? edge["targetId"].getString() : "未知目标";
                std::string id = edge.hasKey("id") && edge["id"].isString()
                    ? edge["id"].getString() : "无ID";
                
                std::cout << "  " << (i + 1) << ". 从 " << sourceId << " 到 " 
                          << targetId << " (边ID: " << id << ")\n";
            }
        }
        std::cout << "\n";
    }
    
    // 分析规则
    if (json.hasKey("rules") && json["rules"].isArray()) {
        std::cout << "规则定义:\n";
        const auto& rules = json["rules"].getArray();
        std::cout << "  总数: " << rules.size() << " 条规则\n";
        
        for (size_t i = 0; i < rules.size(); i++) {
            const auto& rule = rules[i];
            if (rule.isObject()) {
                std::string id = rule.hasKey("id") && rule["id"].isString()
                    ? rule["id"].getString() : "规则" + std::to_string(i + 1);
                
                std::cout << "  " << (i + 1) << ". " << id << ":\n";
                
                if (rule.hasKey("description") && rule["description"].isString()) {
                    std::cout << "      描述: " << rule["description"].getString() << "\n";
                }
                
                if (rule.hasKey("condition") && rule["condition"].isString()) {
                    std::cout << "      条件: " << rule["condition"].getString() << "\n";
                }
                
                if (rule.hasKey("action") && rule["action"].isString()) {
                    std::cout << "      动作: " << rule["action"].getString() << "\n";
                }
                
                if (i < rules.size() - 1) std::cout << "\n";
            }
        }
        std::cout << "\n";
    }
}

int main() {
    try {
        // 读取JSON文件
        std::ifstream file("test.json");
        if (!file.is_open()) {
            std::cerr << "错误: 无法打开 test.json 文件\n";
            return 1;
        }
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string jsonContent = buffer.str();
        file.close();
        
        // 解析JSON
        JsonParser parser(jsonContent);
        JsonValue json = parser.parse();
        
        // 分析并打印结构
        analyzeGoRulesJson(json);
        
        // 可选：打印原始JSON（调试用）
        std::cout << "=" << std::string(50, '=') << "\n";
        std::cout << "原始JSON内容预览（前500字符）:\n";
        if (jsonContent.length() > 500) {
            std::cout << jsonContent.substr(0, 500) << "...\n";
        } else {
            std::cout << jsonContent << "\n";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}