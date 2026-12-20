import Yuzu;

int main(int argc, char** argv)
{
    Yuzu::ProfileZone zone{"Scope"};
    
    std::this_thread::sleep_for(std::chrono::seconds(3));

    Yuzu::Logger::Error("Error");
    Yuzu::Logger::Warning("Warning");
    Yuzu::Logger::Info("Info");
}
