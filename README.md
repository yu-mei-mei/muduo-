# Reactor 网络库

基于 Reactor 模型的多线程 C++ 网络库，参考 muduo 设计实现。核心代码集中在 `source/server.hpp` 单头文件中。

## 架构

```
┌──────────────────────────────────────────┐
│              EventLoop                   │
│  ┌────────┐  ┌─────────┐  ┌──────────┐  │
│  │ Poller │  │ Channel │  │ TimerWheel│  │
│  │(epoll) │  │(fd+回调)│  │(时间轮)  │  │
│  └────────┘  └─────────┘  └──────────┘  │
│  ┌──────────────────────────────────┐    │
│  │        任务队列 + eventfd        │    │
│  └──────────────────────────────────┘    │
└──────────────────────────────────────────┘
           │ accept 新连接
           ▼
┌──────────────────────────────────────────┐
│  Acceptor                                │
│  (监听 socket → 创建 Connection)         │
└──────────────────────────────────────────┘
           │
           ▼
┌──────────────────────────────────────────┐
│  Connection × N                          │
│  ┌─ Socket (非阻塞 I/O)                 │
│  ├─ Channel (事件分发)                   │
│  ├─ in_buffer / out_buffer               │
│  └─ 用户回调 (connected/message/closed)  │
└──────────────────────────────────────────┘
```

## 核心组件

| 组件 | 功能 |
|------|------|
| **Buffer** | 双指针读写缓冲区，支持动态扩容和头部搬移 |
| **Socket** | socket 系统调用封装（非阻塞、地址重用等） |
| **Channel** | fd 与事件回调的绑定，每种事件类型独立回调 |
| **Poller** | epoll 封装，负责事件注册与就绪查询 |
| **EventLoop** | 事件循环驱动（Poll → HandleEvent → RunAllTask） |
| **TimerWheel** | 基于时间轮的定时器管理，O(1) 添加/取消 |
| **LoopThreadPool** | 线程池管理，Round-Robin 分配 EventLoop |
| **Connection** | TCP 连接全生命周期管理，含优雅关闭 |
| **Acceptor** | 监听 socket，接收新连接 |
| **Any** | 类型擦除容器，用于存储协议上下文 |

## 设计要点

- **One Loop Per Thread**：每个 EventLoop 绑定一个线程，I/O 操作串行化
- **跨线程唤醒**：通过 eventfd + 任务队列实现线程间任务投递，内部无需加锁
- **优雅关闭**：ShutdownInLoop 等待数据发完才释放连接，避免数据丢失
- **非活跃连接管理**：时间轮定时器自动清理超时空闲连接
- **协议升级**：Upgrade 接口支持运行时切换协议（如 HTTP → WebSocket）

## 编译

```bash
cd source
make
```

依赖：C++11，Linux（epoll），无第三方库。

## 使用示例

```cpp
#include "server.hpp"

int main() {
    EventLoop loop;

    Acceptor acceptor(&loop, 8080);
    acceptor.SetAcceptCallback([&](int fd) {
        // 处理新连接...
    });

    loop.Start();  // 启动事件循环
    return 0;
}
```

## 项目结构

```
cpp/
├── source/
│   ├── server.hpp    # 网络库核心（单头文件）
│   ├── main.cc       # 测试入口
│   └── makefile
├── processpool/       # 多进程模型示例（单独的项目）
│   ├── ProcessPool.hpp
│   ├── Channel.hpp
│   ├── Task.hpp
│   └── main.cc
└── myet/              # 基础 socket 编程练习
    ├── tcp_srv.cc
    ├── tcp_cli.cc
    └── eventfd.c
```

## TODO

- [ ] 拆分头文件为多模块 hpp/cpp
- [ ] 修正时间轮超过 60 秒定时器绕回问题
- [ ] Acceptor 设置非阻塞
- [ ] 批量 epoll_ctl 更新事件
- [ ] Buffer 水位保护
- [ ] 增加 HTTP server example

## 参考

- [muduo](https://github.com/chenshuo/muduo) - 陈硕的 C++ 网络库
- 《Linux 多线程服务端编程》- 陈硕
