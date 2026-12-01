#ifndef APLMCPBRIDGE_H
#define APLMCPBRIDGE_H

class APLMcpBridge
{
public:
    // 轻量 stdio -> 本地 HTTP MCP 桥接（无需 GUI，供仅支持 stdio 的 AI 客户端调用）
    static int run(int argc, char* argv[], int port);
};

#endif // APLMCPBRIDGE_H
