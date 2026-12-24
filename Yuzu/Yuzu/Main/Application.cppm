export module Yuzu.Main:Application;
import Yuzu.Core;

export namespace Yuzu {
    class Application
    {
    public:
        Application() {}
        virtual ~Application() = default;

        Application(const Application& other) = delete;
        Application& operator=(const Application& other) = delete;

        Application(Application&& other) = delete;
        Application& operator=(Application&& other) = delete;

        virtual void Update(F32 ts) = 0;
        virtual void FixedUpdate(F32 ts) = 0;
        virtual void Render() = 0;

        bool IsRunning() const { return m_Running; }

    protected:
        bool m_Running = true;
    };
} // namespace Yuzu
