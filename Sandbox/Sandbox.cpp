import Yuzu;

namespace {
    class Sandbox : public Yuzu::Application
    {
    public:
        void Update(Yuzu::F32 ts) override {}
        void FixedUpdate(Yuzu::F32 ts) override { Yuzu::Logger::Info("FixedUpdate"); }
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
