# 기숙사 출입 카드 인증을 위한 자료구조 성능 비교 실험

## 1. 프로젝트 소개

이 프로젝트는 기숙사 출입 카드 인증 시스템을 가정하여 세 가지 자료구조의 데이터 검색 및 관리 성능을 비교하는 실험이다.

기숙사 출입 시스템에서는 카드 ID를 이용해 사용자의 출입 권한을 확인해야 한다. 이때 데이터의 저장 및 검색 방식에 따라 처리 속도와 메모리 사용량이 달라질 수 있다.

본 실험에서는 다음 세 가지 자료구조를 C 언어로 구현하고, 동일한 데이터와 조건에서 성능을 비교하였다.

- **Linear Search (선형 탐색)**
- **Hash Table (해시 테이블, Separate Chaining)**
- **B+ Tree (B+ 트리)**

## 2. 비교 대상

| 자료구조 | 구현 방식 | 주요 특징 |
|---|---|---|
| Linear Search | 배열을 처음부터 순차적으로 탐색 | 구현이 간단하지만 데이터가 많아질수록 검색 시간이 증가 |
| Hash Table | Separate Chaining 방식의 충돌 처리 및 동적 크기 조정 | 평균적으로 빠른 검색 가능 |
| B+ Tree | 차수 32의 B+ 트리와 연결된 리프 노드 | 정렬된 데이터 관리와 범위 검색에 적합 |

## 3. 실험 환경 및 조건

- **프로그래밍 언어:** C (C17)
- **컴파일러:** GCC
- **컴파일 옵션:** `-std=c17 -Wall -Wextra -O2`
- **난수 시드:** 2026
- **데이터 크기:** 1,000 / 10,000 / 100,000 / 1,000,000개
- **측정 횟수:** 각 실험 5회 반복 후 평균값 사용
- **측정 시간:** C 언어의 `clock()` 함수 사용

### 측정 항목

1. 성공 검색 시간: 존재하는 카드 ID 검색
2. 실패 검색 시간: 존재하지 않는 카드 ID 검색
3. 삽입 시간: 새로운 카드 ID 삽입
4. 삭제 시간: 기존 카드 ID 삭제
5. 범위 검색 시간: 지정된 범위에 포함되는 카드 ID 검색
6. 메모리 사용량: 각 자료구조가 사용하는 메모리 크기 추정

각 자료구조는 동일한 데이터와 검색 조건을 사용하여 비교하였다.

## 4. 프로젝트 구조

```text
.
├── include/
│   ├── linear_search.h
│   ├── hash_table.h
│   └── bplus_tree.h
│
├── src/
│   ├── linear_search.c
│   ├── hash_table.c
│   └── bplus_tree.c
│
├── tests/
│   ├── benchmark.c
│   ├── benchmark_insert_delete.c
│   ├── benchmark_range_memory.c
│   ├── benchmark_skew.c
│   ├── test_hash_table.c
│   ├── test_hash_table_resize.c
│   ├── test_bplus_tree.c
│   ├── test_bplus_tree_delete.c
│   └── test_bplus_tree_random.c
│
├── data/
│   ├── search.csv
│   ├── insert_delete.csv
│   ├── range_memory.csv
│   └── graphs/
│       ├── search_success.png
│       ├── search_failure.png
│       ├── insert_time.png
│       ├── delete_time.png
│       ├── range_search.png
│       └── memory_usage.png
│
└── scripts/
    └── plot_results.py
```

## 5. 실행 방법

### 5.1. 개발 환경 준비

GitHub Codespaces 또는 GCC가 설치된 Linux 환경에서 저장소를 실행한다.

Python과 Matplotlib가 설치되어 있지 않다면 다음 명령어를 실행한다.

```bash
python3 -m pip install matplotlib
```
### 5.2. 실험 입력 데이터 생성 방법

실험에서는 별도의 대용량 입력 데이터 파일을 사용하지 않고, 벤치마크 프로그램 내부에서 입력 데이터를 생성하도록 구현하였다.

데이터 생성 코드: 각 벤치마크 C 파일 내부의 데이터 생성 함수

난수 시드: 2026

데이터 크기: 1,000 / 10,000 / 100,000 / 1,000,000개

카드 ID: 8자리 양의 정수

데이터 생성 및 측정 프로그램:

tests/benchmark.c

tests/benchmark_insert_delete.c

tests/benchmark_range_memory.c

각 벤치마크 프로그램을 실행하면 실험에 필요한 데이터가 생성되며, 측정 결과는 data/ 디렉터리의 CSV 파일에 저장된다.

따라서 별도의 입력 데이터 파일을 업로드하지 않아도 저장소에 포함된 소스 코드를 통해 실험 데이터를 재생성할 수 있다.

- 저장 키: MIN_CARD_ID + 2*i (짝수 오프셋)를 섞어서 사용
- 실패 검색 쿼리: 키 범위 안의 홀수 오프셋(저장되지 않은 값)
- 삽입·삭제 ID: 홀수 오프셋에 흩어 배치 (new_id)
- 치우친 입력 실험: tests/benchmark_skew.c (연속 ID vs 1024 간격 ID)
  실행: cc -std=c17 -O2 -Iinclude -o tests/benchmark_skew.out tests/benchmark_skew.c src/hash_table.c src/bplus_tree.c && ./tests/benchmark_skew.out

### 5.3. 검색 성능 실험

저장소의 최상위 디렉터리에서 다음 명령어를 실행한다.

```bash
cc -std=c17 -Wall -Wextra -O2 -Iinclude \
-o tests/benchmark.out \
tests/benchmark.c \
src/linear_search.c src/hash_table.c src/bplus_tree.c

./tests/benchmark.out
```

### 5.4. 삽입 및 삭제 성능 실험

```bash
cc -std=c17 -Wall -Wextra -O2 -Iinclude \
-o tests/benchmark_insert_delete.out \
tests/benchmark_insert_delete.c \
src/linear_search.c src/hash_table.c src/bplus_tree.c

./tests/benchmark_insert_delete.out
```

### 5.5. 범위 검색 및 메모리 사용량 실험

```bash
cc -std=c17 -Wall -Wextra -O2 -Iinclude \
-o tests/benchmark_range_memory.out \
tests/benchmark_range_memory.c \
src/linear_search.c src/hash_table.c src/bplus_tree.c

./tests/benchmark_range_memory.out
```

### 5.6. 그래프 생성

세 가지 벤치마크를 실행하여 CSV 결과 파일을 생성한 뒤 다음 명령어를 실행한다.

```bash
python3 scripts/plot_results.py
```

생성된 그래프는 `data/graphs/` 디렉터리에 저장된다.

> 주의: 벤치마크 프로그램을 다시 실행하면 기존 CSV 결과 파일이 새 측정 결과로 덮어써질 수 있다. 기존 실험 결과를 보존하려면 실행 전에 CSV 파일을 별도로 백업하는 것이 좋다.

## 6. 실험 결과 파일

실험 결과는 CSV 파일로 저장하며, 이를 바탕으로 총 6개의 그래프를 생성한다.

| 파일 | 내용 |
|---|---|
| `data/search.csv` | 성공 검색 및 실패 검색 시간 |
| `data/insert_delete.csv` | 삽입 및 삭제 시간 |
| `data/range_memory.csv` | 범위 검색 시간 및 메모리 사용량 |

### 생성 그래프

- `search_success.png`: 성공 검색 성능 비교
- `search_failure.png`: 실패 검색 성능 비교
- `insert_time.png`: 삽입 성능 비교
- `delete_time.png`: 삭제 성능 비교
- `range_search.png`: 범위 검색 성능 비교
- `memory_usage.png`: 메모리 사용량 비교

## 7. 주요 구현 특징

### Linear Search
- 배열을 이용한 순차 탐색
- 별도의 인덱스 구조 없이 데이터 관리

### Hash Table
- Separate Chaining 방식으로 해시 충돌 처리
- 해시 함수로 카드 ID를 테이블 용량으로 나눈 나머지 사용
- 적재율이 0.75를 초과하면 테이블 크기를 확장하는 동적 리사이징 구현

### B+ Tree
- 차수 32로 구현
- 내부 노드와 리프 노드를 구분하여 데이터 관리
- 리프 노드 간 연결을 통해 범위 검색 지원
- 삽입, 삭제, 노드 분할 및 병합 구현

## 8. 참고 사항

- 본 실험은 기숙사 출입 카드 인증 상황을 가정한 자료구조 성능 비교 실험이다.
- 실험에 사용하는 카드 ID 데이터는 벤치마크 코드 내부에서 생성한다.
- CSV 파일은 벤치마크 실행 결과를 저장한 파일이다.
- 측정 결과는 실행 환경과 시스템 상태에 따라 달라질 수 있다.
- 매우 짧은 실행 시간은 측정 오차 및 시스템 환경의 영향을 받을 수 있다.

## 9. 목적

본 실험의 목적은 자료구조별 시간 복잡도와 공간 복잡도를 실제 측정 결과와 비교하고, 각 자료구조가 기숙사 출입 카드 인증 시스템과 같은 데이터 관리 상황에서 어떤 장단점을 가지는지 분석하는 것이다.
