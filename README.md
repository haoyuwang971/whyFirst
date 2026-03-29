# GoRules JSON 解析器 (C++版本)

## 项目说明
本项目实现了读取 GoRules 生成的 `test.json` 文件并打印其输入输出结构的功能。使用纯C++实现，不依赖外部JSON库。

## 文件结构
- `main.cpp` - C++主程序（包含完整的JSON解析器）
- `test.json` - GoRules生成的JSON文件
- `README.md` - 说明文档

## 功能特性
1. **完整的JSON解析器** - 支持所有JSON数据类型
2. **纯C++实现** - 不依赖任何外部库
3. **结构化输出** - 清晰显示JSON结构
4. **错误处理** - 完善的异常处理机制

## 使用方法

### 编译运行
#### Windows (使用Visual Studio):
```bash
cl /EHsc main.cpp /Fe:main.exe
main.exe
```

#### Windows (使用MinGW/g++):
```bash
g++ -std=c++11 main.cpp -o main.exe
main.exe
```

#### Linux/Mac:
```bash
g++ -std=c++11 main.cpp -o main
./main
```

### 在线编译器
1. 访问 https://replit.com 或 https://www.onlinegdb.com
2. 上传 `main.cpp` 和 `test.json` 文件
3. 编译运行

## 程序输出
程序将解析 `test.json` 文件并显示以下信息：
1. **节点** - 输入/输出节点信息
2. **连接边** - 节点之间的连接关系
3. **规则定义** - 规则的条件和动作

## 示例输出
```
=== GoRules JSON 结构分析 ===

节点 (输入/输出):
  总数: 2 个节点
  1. inputNode: request (ID: 43761904-da97-4a92-b05f-c841b7920ea4)
  2. outputNode: response (ID: a866cae5-30f6-4cf2-a39c-1a577e3706db)

连接边:
  总数: 1 条边
  1. 从 43761904-da97-4a92-b05f-c841b7920ea4 到 a866cae5-30f6-4cf2-a39c-1a577e3706db (边ID: c1d368d8-f58c-4896-bca6-8715f81974e8)

规则定义:
  总数: 2 条规则
  1. rule1:
      描述: This is the first rule.
      条件: if x > 10
      动作: print('x is greater than 10')

  2. rule2:
      描述: This is the second rule.
      条件: if y < 5
      动作: print('y is less than 5')
```

## 代码结构
### 主要类
1. **JsonValue** - JSON值容器类
   - 支持所有JSON数据类型
   - 类型检查和值获取方法
   - 数组和对象访问操作符

2. **JsonParser** - JSON解析器类
   - 完整的JSON语法解析
   - 支持转义字符处理
   - 错误检测和异常抛出

3. **辅助函数**
   - `analyzeGoRulesJson()` - 分析GoRules JSON结构
   - `printJsonValue()` - 打印JSON值（调试用）

## 依赖
- C++11或更高版本
- 标准库：`<iostream>`, `<fstream>`, `<string>`, `<vector>`, `<map>`, `<sstream>`, `<iomanip>`

## 故障排除
1. **编译错误**：确保使用C++11或更高版本
2. **文件找不到**：确保 `test.json` 文件在同一目录
3. **JSON解析错误**：检查JSON文件格式是否正确

## 扩展功能
如需添加更多功能（如JSON验证、数据导出等），可修改以下部分：
1. `analyzeGoRulesJson()` 函数 - 添加更多分析逻辑
2. `JsonValue` 类 - 添加序列化方法
3. `JsonParser` 类 - 支持更多JSON特性