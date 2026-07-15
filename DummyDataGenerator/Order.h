#pragma once
#include <string>
#include "Json.h"

// PRD 5.2 / 6장 주문(Order) 도메인 모델과 상태 흐름
struct Order {
    std::string orderNo;      // 예: "ORD-20260416-0001"
    std::string sampleId;     // 주문 대상 시료 ID
    std::string customerName;
    int quantity = 0;
    std::string status;       // RESERVED / REJECTED / PRODUCING / CONFIRMED / RELEASED

    JsonValue toJson() const {
        JsonValue obj = JsonValue::makeObject();
        obj.set("orderNo", JsonValue::makeString(orderNo));
        obj.set("sampleId", JsonValue::makeString(sampleId));
        obj.set("customerName", JsonValue::makeString(customerName));
        obj.set("quantity", JsonValue::makeInt(quantity));
        obj.set("status", JsonValue::makeString(status));
        return obj;
    }

    static Order fromJson(const JsonValue& obj) {
        Order o;
        if (const JsonValue* v = obj.find("orderNo")) o.orderNo = v->asString();
        if (const JsonValue* v = obj.find("sampleId")) o.sampleId = v->asString();
        if (const JsonValue* v = obj.find("customerName")) o.customerName = v->asString();
        if (const JsonValue* v = obj.find("quantity")) o.quantity = static_cast<int>(v->asInt());
        if (const JsonValue* v = obj.find("status")) o.status = v->asString();
        return o;
    }
};
