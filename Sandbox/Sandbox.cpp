import Yuzu;

int main(int argc, char** argv)
{
    std::vector<std::string> args(argc);
    for (Yuzu::U32 i = 0; i < argc; i++)
        args[i] = argv[i];

    Yuzu::Main::Run(std::move(args));
}
