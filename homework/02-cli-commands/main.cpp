#include <iostream>

enum class Command : int { Exit = 0, ShowStatus = 1, Start = 2, Stop = 3 };
enum class Status { Stopped, Running };
enum class CommandError { None, AlreadyRunning, TemperatureOutsideStartRange };
enum class ExitCode : int { Ok = 0, InputError = 1, InvalidTemperature = 2 };

const int MIN_T = -50, MAX_T = 100, MIN_START = 0, MAX_START = 40, LIMIT = 10;

bool isValidTemperature(int t) {
    return t >= MIN_T && t <= MAX_T;
}

CommandError validateCommand(Command cmd, Status status, int t) {
    if (cmd == Command::Start) {
        if (status == Status::Running) return CommandError::AlreadyRunning;
        if (t < MIN_START || t > MAX_START) return CommandError::TemperatureOutsideStartRange;
    }
    return CommandError::None;
}

Status executeCommand(Command cmd, Status status) {
    if (cmd == Command::Start) return Status::Running;
    if (cmd == Command::Stop) return Status::Stopped;
    return status;
}

void printResult(Command cmd, Status status, CommandError err) {
    if (err != CommandError::None) {
        std::cout << "Start denied\n";
        return;
    }
    if (cmd == Command::ShowStatus) std::cout << "Status\n";
    else if (cmd == Command::Start) std::cout << "Started\n";
    else if (cmd == Command::Stop) std::cout << "Stopped\n";

    std::cout << "Running: " << (status == Status::Running) << "\n";
}

ExitCode runSession(int temp) {
    Status status = Status::Stopped;
    int count = 0;
    std::cout << std::boolalpha;

    while (count < LIMIT) {
        int code;
        std::cout << "Command 0/1/2/3: ";
        if (!(std::cin >> code)) {
            std::cout << "Input error\n";
            return ExitCode::InputError;
        }

        if (code < 0 || code > 3) {
            std::cout << "Unknown command\n";
            continue;
        }

        Command cmd = static_cast<Command>(code);
        if (cmd == Command::Exit) break;

        CommandError err = validateCommand(cmd, status, temp);
        if (err != CommandError::None) {
            printResult(cmd, status, err);
            continue;
        }

        status = executeCommand(cmd, status);
        count++;
        printResult(cmd, status, err);
    }

    std::cout << "Completed: " << count << "\n";
    std::cout << "Count: " << count << "\n";
    return ExitCode::Ok;
}

int main() {
    int temp;
    std::cout << "Temperature: ";
    if (!(std::cin >> temp)) {
        std::cout << "Input error\n";
        return static_cast<int>(ExitCode::InputError);
    }
    if (!isValidTemperature(temp)) {
        std::cout << "Invalid temperature\n";
        return static_cast<int>(ExitCode::InvalidTemperature);
    }

    return static_cast<int>(runSession(temp));
}