#include <iostream>
#include <string>
#include <optional>
#include <ctime>
#include <Windows.h>
#include "SampleRepository.h"
#include "OrderRepository.h"
#include "DummyDataGenerator.h"

namespace {

std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return trim(line);
}

std::optional<int> readOptionalInt(const std::string& prompt) {
    std::string line = readLine(prompt);
    if (line.empty()) return std::nullopt;
    try {
        return std::stoi(line);
    } catch (...) {
        return std::nullopt;
    }
}

int readPositiveCount(const std::string& prompt) {
    while (true) {
        auto n = readOptionalInt(prompt);
        if (n.has_value() && *n > 0) return *n;
        std::cout << "1 이상의 정수를 입력해주세요.\n";
    }
}

std::string todayYyyymmdd() {
    std::time_t t = std::time(nullptr);
    std::tm tmBuf{};
    localtime_s(&tmBuf, &t);
    char buf[16];
    std::strftime(buf, sizeof(buf), "%Y%m%d", &tmBuf);
    return std::string(buf);
}

void printSample(const Sample& s) {
    std::cout << "  [" << s.id << "] " << s.name
               << " | 평균생산시간 " << s.avgProductionTimeMin << " min/ea"
               << " | 수율 " << s.yield
               << " | 재고 " << s.stock << " ea\n";
}

void printOrder(const Order& o) {
    std::cout << "  [" << o.orderNo << "] 시료 " << o.sampleId
               << " | 고객 " << o.customerName
               << " | 수량 " << o.quantity << " ea"
               << " | 상태 " << o.status << "\n";
}

int generateSamples(SampleRepository& sampleRepo, DummyDataGenerator& generator, int count) {
    std::cout << "\n=== 시료 더미 " << count << "개 생성 ===\n";
    for (int i = 0; i < count; ++i) {
        Sample s = generator.generateSample(sampleRepo.nextId());
        sampleRepo.append(s);
        printSample(s);
    }
    std::cout << "생성 완료. 현재 총 시료 수: " << sampleRepo.listAll().size() << "건\n";
    return static_cast<int>(sampleRepo.listAll().size());
}

void generateOrders(SampleRepository& sampleRepo, OrderRepository& orderRepo,
                     DummyDataGenerator& generator, int count) {
    if (sampleRepo.listAll().empty()) {
        std::cout << "\n등록된 시료가 없어 주문 더미를 생성할 수 없습니다. 먼저 시료 더미를 생성해주세요.\n";
        return;
    }

    std::cout << "\n=== 주문 더미 " << count << "개 생성 ===\n";
    std::string today = todayYyyymmdd();
    for (int i = 0; i < count; ++i) {
        Order o = generator.generateOrder(orderRepo.nextOrderNo(today), sampleRepo.listAll());
        orderRepo.append(o);
        printOrder(o);
    }
    std::cout << "생성 완료. 현재 총 주문 수: " << orderRepo.listAll().size() << "건\n";
}

void printMenu() {
    std::cout << "\n========== DummyDataGenerator ==========\n";
    std::cout << "1. 시료 더미 생성\n";
    std::cout << "2. 주문 더미 생성\n";
    std::cout << "3. 전체 더미 생성 (시료 + 주문)\n";
    std::cout << "0. 종료\n";
    std::cout << "=========================================\n";
}

} // namespace

int main() {
    // app.manifest의 activeCodePage=UTF-8 설정만으로는 Visual Studio 디버깅 실행
    // 환경에서 콘솔 코드페이지가 UTF-8로 반영되지 않는 경우가 있어, 런타임에도
    // 명시적으로 설정해 이중으로 보장한다.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    SampleRepository sampleRepo("data/samples.json");
    OrderRepository orderRepo("data/orders.json");
    sampleRepo.load();
    orderRepo.load();

    DummyDataGenerator generator;

    while (true) {
        printMenu();
        std::string choice = readLine("메뉴를 선택하세요: ");

        if (choice == "1") {
            int count = readPositiveCount("생성할 시료 개수: ");
            generateSamples(sampleRepo, generator, count);
        } else if (choice == "2") {
            int count = readPositiveCount("생성할 주문 개수: ");
            generateOrders(sampleRepo, orderRepo, generator, count);
        } else if (choice == "3") {
            int sampleCount = readPositiveCount("생성할 시료 개수: ");
            generateSamples(sampleRepo, generator, sampleCount);
            int orderCount = readPositiveCount("생성할 주문 개수: ");
            generateOrders(sampleRepo, orderRepo, generator, orderCount);
        } else if (choice == "0") {
            std::cout << "프로그램을 종료합니다.\n";
            break;
        } else {
            std::cout << "올바른 메뉴 번호를 입력해주세요.\n";
        }
    }

    return 0;
}
