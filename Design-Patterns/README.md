# C++ 设计模式教程

> 面向 C++ 学习者的 GoF 23 种设计模式入门教程，含可编译运行的示例代码。

## 目录结构

```
Design-Patterns/
├── README.md                 # 本文件
├── Article/                  # 教程文章
│   ├── 00-如何学习设计模式.md
│   ├── 01-创建型模式.md
│   ├── 02-结构型模式.md
│   └── 03-行为型模式.md
└── Code/                     # C++ 示例代码
    ├── CMakeLists.txt
    ├── main.cpp
    ├── creational/
    ├── structural/
    └── behavioral/
```

## 快速开始

需要 C++17 编译器（推荐 g++ 或 clang++）。

```bash
cd Design-Patterns/Code
mkdir build && cd build
cmake -DCMAKE_CXX_COMPILER=g++ ..
cmake --build .
./design_patterns_demo
```

## 推荐阅读顺序

1. [如何学习设计模式](Article/00-如何学习设计模式.md)
2. [创建型模式](Article/01-创建型模式.md) → 运行 `creational/` 示例
3. [结构型模式](Article/02-结构型模式.md) → 运行 `structural/` 示例
4. [行为型模式](Article/03-行为型模式.md) → 运行 `behavioral/` 示例

## 模式速查表

| 分类 | 模式 | 核心意图 |
|------|------|----------|
| 创建型 | 单例 Singleton | 全局唯一实例 |
| 创建型 | 工厂方法 Factory Method | 子类决定创建哪种对象 |
| 创建型 | 抽象工厂 Abstract Factory | 创建一族相关对象 |
| 创建型 | 建造者 Builder | 分步构建复杂对象 |
| 创建型 | 原型 Prototype | 通过克隆创建对象 |
| 结构型 | 适配器 Adapter | 接口转换 |
| 结构型 | 桥接 Bridge | 抽象与实现分离 |
| 结构型 | 组合 Composite | 树形结构统一处理 |
| 结构型 | 装饰器 Decorator | 动态添加职责 |
| 结构型 | 外观 Facade | 简化子系统接口 |
| 结构型 | 享元 Flyweight | 共享细粒度对象 |
| 结构型 | 代理 Proxy | 控制对象访问 |
| 行为型 | 责任链 Chain of Responsibility | 请求沿链传递 |
| 行为型 | 命令 Command | 请求封装为对象 |
| 行为型 | 解释器 Interpreter | 语法规则解释 |
| 行为型 | 迭代器 Iterator | 顺序访问集合 |
| 行为型 | 中介者 Mediator | 对象间解耦通信 |
| 行为型 | 备忘录 Memento | 保存/恢复状态 |
| 行为型 | 观察者 Observer | 一对多通知 |
| 行为型 | 状态 State | 状态驱动行为 |
| 行为型 | 策略 Strategy | 算法可替换 |
| 行为型 | 模板方法 Template Method | 固定骨架，子类填细节 |
| 行为型 | 访问者 Visitor | 在不改类的前提下添加操作 |
