#include <iostream>
#include <fstream>
#include <string>
#include <memory>

// Базовый класс команды логирования
class LogCommand {
public:
    virtual ~LogCommand() = default;
    virtual void print(const std::string& message) = 0;
};

// Конкретная команда для вывода в консоль
class ConsoleLogCommand : public LogCommand {
public:
    void print(const std::string& message) override {
        std::cout << "Console Log: " << message << std::endl;
    }
};

// Конкретная команда для вывода в файл
class FileLogCommand : public LogCommand {
public:
    explicit FileLogCommand(const std::string& filePath) : filePath_(filePath) {}

    void print(const std::string& message) override {
        std::ofstream file(filePath_, std::ios::app);
        if (file.is_open()) {
            file << "File Log: " << message << std::endl;
            file.close();
        }
        else {
            std::cerr << "Unable to open file: " << filePath_ << std::endl;
        }
    }

private:
    std::string filePath_;
};

// Функция для выполнения команды логирования
void print(LogCommand& command, const std::string& message) {
    command.print(message);
}

int main() {
    // Создаем команды
    ConsoleLogCommand consoleLog;
    FileLogCommand fileLog("log.txt");

    // Выполняем команды
    print(consoleLog, "This is a console log message");
    print(fileLog, "This is a file log message");

    // Можно использовать полиморфно через указатели/ссылки на базовый класс
    LogCommand& log1 = consoleLog;
    LogCommand& log2 = fileLog;

    print(log1, "Another console message");
    print(log2, "Another file message");

    return 0;

}