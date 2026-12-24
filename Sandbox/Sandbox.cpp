import Yuzu;

namespace {
    class Sandbox : public Yuzu::Application
    {
    public:
        Sandbox()
        {
            m_WindowClosedConnection =
                    Yuzu::Engine::GetEventBus().Connect<Yuzu::WindowClosedEvent>([this](const Yuzu::WindowClosedEvent&) {
                        m_Running = false;
                        return Yuzu::EventState::Continue;
                    });
        }

        void Update(Yuzu::F32 ts) override {}

        void FixedUpdate(Yuzu::F32 ts) override {}

        void Render() override {}

    private:
        Yuzu::EventConnection<Yuzu::WindowClosedEvent> m_WindowClosedConnection;
    };

    Yuzu::Application* CreateApplication(std::vector<std::string>&&) { return new Sandbox; }
} // namespace

int main(int argc, char** argv)
{
    std::vector<std::string> args(argc);
    for (Yuzu::U32 i = 0; i < argc; i++)
        args[i] = argv[i];

    Yuzu::Main::Run(std::move(args), CreateApplication);
}
