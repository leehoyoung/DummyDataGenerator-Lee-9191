#pragma once
#include <random>
#include <vector>
#include "Sample.h"
#include "Order.h"

// 무작위 값으로 Sample/Order 인스턴스를 만드는 순수 생성기.
// 파일 저장이나 ID 채번(기존 데이터 대비 다음 번호 계산)은 Repository의 책임이므로,
// 이 클래스는 호출자가 넘겨준 id/orderNo를 그대로 사용한다.
class DummyDataGenerator {
public:
    DummyDataGenerator();

    Sample generateSample(const std::string& id);

    // availableSamples가 비어 있으면 std::invalid_argument를 던진다
    // (주문은 반드시 실제 등록된 시료를 참조해야 하므로).
    Order generateOrder(const std::string& orderNo, const std::vector<Sample>& availableSamples);

private:
    std::mt19937 rng_;

    std::string randomSampleName();
    std::string randomCustomerName();
    std::string randomStatus();
};
