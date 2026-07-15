#include "DummyDataGenerator.h"
#include <stdexcept>
#include <cmath>

namespace {

const std::vector<std::string>& materialPool() {
    static const std::vector<std::string> pool = {
        "실리콘 웨이퍼", "GaN 에피택셜", "SiC 파워기판", "포토레지스트",
        "산화막 웨이퍼", "질화막 웨이퍼", "갈륨비소 웨이퍼", "인화인듐 웨이퍼",
    };
    return pool;
}

const std::vector<std::string>& sizePool() {
    static const std::vector<std::string> pool = {
        "4인치", "6인치", "8인치", "12인치", "PR7", "SiO2",
    };
    return pool;
}

const std::vector<std::string>& customerPool() {
    static const std::vector<std::string> pool = {
        "삼성전자 파운드리", "SK하이닉스", "LG이노텍", "DB하이텍",
        "카이스트 반도체연구소", "포항공대 나노랩", "서울대 반도체공동연구소",
        "팹리스코리아", "한양대 마이크로전자연구소", "국가나노기술연구원",
    };
    return pool;
}

const std::vector<std::string>& statusPool() {
    static const std::vector<std::string> pool = {
        "RESERVED", "REJECTED", "PRODUCING", "CONFIRMED", "RELEASED",
    };
    return pool;
}

} // namespace

DummyDataGenerator::DummyDataGenerator() : rng_(std::random_device{}()) {}

std::string DummyDataGenerator::randomSampleName() {
    std::uniform_int_distribution<size_t> materialDist(0, materialPool().size() - 1);
    std::uniform_int_distribution<size_t> sizeDist(0, sizePool().size() - 1);
    return materialPool()[materialDist(rng_)] + "-" + sizePool()[sizeDist(rng_)];
}

std::string DummyDataGenerator::randomCustomerName() {
    std::uniform_int_distribution<size_t> dist(0, customerPool().size() - 1);
    return customerPool()[dist(rng_)];
}

std::string DummyDataGenerator::randomStatus() {
    std::uniform_int_distribution<size_t> dist(0, statusPool().size() - 1);
    return statusPool()[dist(rng_)];
}

Sample DummyDataGenerator::generateSample(const std::string& id) {
    std::uniform_real_distribution<double> timeDist(0.1, 2.0);
    std::uniform_real_distribution<double> yieldDist(0.70, 0.99);
    std::uniform_int_distribution<int> stockDist(0, 1000);

    Sample s;
    s.id = id;
    s.name = randomSampleName();
    s.avgProductionTimeMin = std::round(timeDist(rng_) * 10.0) / 10.0;
    s.yield = std::round(yieldDist(rng_) * 100.0) / 100.0;
    s.stock = stockDist(rng_);
    return s;
}

Order DummyDataGenerator::generateOrder(const std::string& orderNo, const std::vector<Sample>& availableSamples) {
    if (availableSamples.empty()) {
        throw std::invalid_argument("주문을 생성하려면 등록된 시료가 최소 1개 이상 필요합니다.");
    }

    std::uniform_int_distribution<size_t> sampleDist(0, availableSamples.size() - 1);
    std::uniform_int_distribution<int> quantityDist(10, 500);

    Order o;
    o.orderNo = orderNo;
    o.sampleId = availableSamples[sampleDist(rng_)].id;
    o.customerName = randomCustomerName();
    o.quantity = quantityDist(rng_);
    o.status = randomStatus();
    return o;
}
