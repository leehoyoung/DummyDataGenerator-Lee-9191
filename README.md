# DummyDataGenerator

반도체 시료 생산주문관리 시스템(SampleOrderSystem) 개인과제의 PoC 중 하나로,
테스트에 필요한 더미 데이터(시료/주문)를 생성하여 연결된 DB(JSON 파일)에 추가하는
콘솔 도구입니다.

데이터 영속성 방식은 `DataPersistence` PoC의 `JsonValue`/`Repository` 패턴을 그대로
재사용합니다 (새로 발명하지 않음).

## 프로젝트 구성

```
DummyDataGenerator.slnx
DummyDataGenerator/
  Json.h / Json.cpp                 DataPersistence PoC와 동일한 JSON 파서 (외부 의존성 없음)
  Sample.h                          시료(Sample) 모델
  Order.h                           주문(Order) 모델
  SampleRepository.h / .cpp         samples.json 기반 저장소 (load / append / listAll)
  OrderRepository.h / .cpp          orders.json 기반 저장소 (load / append / listAll)
  DummyDataGenerator.h / .cpp       랜덤 더미 데이터 생성 로직 (파일 I/O에 의존하지 않음)
  main.cpp                          콘솔 메뉴 UI
  data/
    samples.json                   초기값 "[]"
    orders.json                    초기값 "[]"
```

## 도메인 모델

PRD(`../SampleOrderSystem/PRD.md`)의 도메인 모델을 그대로 따릅니다.

### 시료 (Sample)

| 속성 | 타입 | 설명 |
|---|---|---|
| id | string | 고유 식별자 (예: `S-001`) |
| name | string | 시료명 |
| avgProductionTimeMin | double | 평균 생산시간 (min/ea) |
| yield | double | 수율 (0~1) |
| stock | int | 현재 재고 수량 |

### 주문 (Order)

| 속성 | 타입 | 설명 |
|---|---|---|
| orderNo | string | 고유 식별자 (예: `ORD-20260416-0001`) |
| sampleId | string | 주문 대상 시료 ID |
| customerName | string | 고객명 |
| quantity | int | 주문 수량 |
| status | string | `RESERVED` / `REJECTED` / `PRODUCING` / `CONFIRMED` / `RELEASED` 중 하나 |

## 더미 데이터 생성 규칙

- **시료 더미**: 자재/공정 이름 풀 + 웨이퍼 규격 풀을 조합해 이름을 만들고, 평균 생산시간
  0.1~2.0 min, 수율 0.70~0.99, 재고 0~1000 범위에서 무작위로 생성합니다. ID는 기존
  `samples.json`의 최대 번호 다음부터 이어서 부여합니다 (`S-001`, `S-002`, ...).
- **주문 더미**: `samples.json`에 등록된 시료 중 하나를 무작위로 골라 `sampleId`로 사용합니다
  (등록된 시료가 없으면 생성을 거부합니다). 고객명은 가상 고객사/연구기관 이름 풀에서,
  수량은 10~500 범위에서, 상태는 5개 상태(RESERVED/REJECTED/PRODUCING/CONFIRMED/RELEASED)에
  균등 확률로 무작위 배정합니다. 주문번호는 `ORD-YYYYMMDD-NNNN` 형식이며 `NNNN`은
  기존 `orders.json`의 최대 번호 다음부터 전역으로 이어서 부여합니다.
- 생성된 더미는 기존 JSON 파일 내용을 **덮어쓰지 않고 뒤에 추가(append)** 됩니다.

## 콘솔 메뉴

```
1. 시료 더미 생성   - 생성할 개수를 입력받아 samples.json에 추가
2. 주문 더미 생성   - 생성할 개수를 입력받아 orders.json에 추가 (samples.json 필요)
3. 전체 더미 생성   - 시료 N개 생성 후, 그 시료들을 포함한 전체 시료 기준으로 주문 M개 생성
0. 종료
```

각 생성 후에는 결과 목록과 현재 총 레코드 수를 화면에 출력합니다.

## 빌드 & 실행

Visual Studio (MSVC v143, C++17, `/utf-8`)로 구성되어 있습니다.

```
MSBuild DummyDataGenerator.slnx /p:Configuration=Debug /p:Platform=x64
```

실행 파일의 작업 디렉터리는 `DummyDataGenerator/` (상대 경로 `data/*.json` 인식을 위해)로
`.vcxproj.user`에 설정되어 있습니다. Visual Studio에서 F5로 바로 실행할 수 있습니다.
