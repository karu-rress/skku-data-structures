# Homework

## Problem 1 (Min Heap and Optimal Merge) — 5점

아래 함수들을 제공하는 최소 힙(min heap, MinHeap.h)을 구현해서 제출하기. 각 함수별 제공하는 기능은 아래와 같음.
- `create` : 비어있는 최소 힙을 생성하여 반환
- `destroy` : 생성한 최소 힙의 메모리를 해제 (제공 함수)
- `isEmpty` : 최소 힙이 비어있으면 1, 아니면 0을 반환 (제공 함수)
- `heapifyUp` : 주어진 인덱스의 원소를 부모와 비교하여 최소 힙 조건을 만족하도록 위로 이동
- `heapifyDown` : 주어진 인덱스의 원소를 자식과 비교하여 최소 힙 조건을 만족하도록 아래로 이동
- `insert` : 새로운 키값을 삽입하고 최소 힙 조건을 유지 (성공 1, 실패 0 반환)
- `getMin` : 최솟값을 반환하되 삭제하지 않음 (빈 힙이면 -1 반환)
- `deleteMin` : 최솟값을 삭제하고 그 값을 반환 (빈 힙이면 -1 반환)
- `mergeCost` : 주어진 파일들을 모두 하나로 병합하는 데 필요한 최소 총비용을 반환
  
**파일 병합 비용**  
여러 개의 파일을 하나로 합치는 상황을 가정함. 한 번에는 두 파일만 병합할 수 있고, 크기가 a와 b인 두 파일을 합치면 크기가 $a+b$인 새 파일이 만들어짐. 이 과제에서는 병합 비용을 $a+b$로 정의하며, 이는 실제 소요 시간이 아니라 파일 크기를 기준으로 한 비용 모델임.  
병합된 파일도 다음 병합에 다시 사용할 수 있음. 각 단계의 병합 비용을 더한 값이 총비용이며, 어떤 파일을 먼저 합치는지에 따라 총비용이 달라질 수 있음. 모든 파일을 하나로 합치는 총비용의 최솟값을 계산해야 함.  
예를 들어 파일 크기가 $[4, 3, 2, 6]$일 때, $(2+3)=5, (4+5)=9, (6+9)=15$ 순서로 병합하면 총비용은 $5+9+15=29$임. 반면 $(4+3)=7, (7+2)=9, (9+6)=15$ 순서로 병합하면 총비용은 $7+9+15=31$임.  

**구현 조건**
- 배열 기반 최소 힙을 사용하며, `data[1]`을 루트로 사용함 (`data[0]`은 사용하지 않음).
- 동일한 키값의 삽입을 허용함. 삽입하는 키값은 양의 정수이며, 최대 원소 수는 `MAX_SIZE(100)`개임.
- `mergeCost`의 입력은 $0 ≤ n ≤ MAX_SIZE$ 및 $1 ≤ weights[i] ≤ 1000$을 만족함. $n$이 $0$ 또는 $1$이면 $0$을 반환함.
- `mergeCost`에서는 직접 구현한 최소 힙을 이용해야 하며, 입력 배열 weights를 수정해서는 안 됨.  
Figure 1의 MinHeap.h 템플릿에서 /* ToDo */ 부분을 구현할 것. 주어진 함수의 이름과 반환형을 변경하지 말 것.

**Figure 1. MinHeap.h 템플릿**  
아래 템플릿에 /* ToDo */ 부분을 작성해야 함. `destroy`, `isEmpty`, `swapValues` 함수는 제공됨.

```c
#ifndef MINHEAP_H
#define MINHEAP_H
 
#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 100
 
typedef struct {
    int data[MAX_SIZE + 1];  // data[0] is unused
    int size;
} MinHeap;
 
MinHeap* create(void);
void destroy(MinHeap* heap);
int isEmpty(const MinHeap* heap);
void heapifyUp(MinHeap* heap, int index);
void heapifyDown(MinHeap* heap, int index);
int insert(MinHeap* heap, int key);
int getMin(const MinHeap* heap);
int deleteMin(MinHeap* heap);
long long mergeCost(const int weights[], int n);
 
static void swapValues(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}
 
void destroy(MinHeap* heap) { free(heap); }
int isEmpty(const MinHeap* heap) {
    return heap == NULL || heap->size == 0;
}
 
MinHeap* create(void) { /* ToDo */ }
void heapifyUp(MinHeap* heap, int index) { /* ToDo */ }
void heapifyDown(MinHeap* heap, int index) { /* ToDo */ }
int insert(MinHeap* heap, int key) { /* ToDo */ }
int getMin(const MinHeap* heap) { /* ToDo */ }
int deleteMin(MinHeap* heap) { /* ToDo */ }
long long mergeCost(const int weights[], int n) { /* ToDo */ }
 
#endif  // MINHEAP_H
```
Figure 1: MinHeap.h 템플릿

**Figure 2. 테스트 코드**  
`MinHeap.h` 구현 후 아래의 `test.c`를 실행하면 다음과 같은 결과가 출력되어야 함.

```c
#include <stdio.h>
#include "MinHeap.h"
 
int main(void) {
    MinHeap* heap = create();
    int values[] = {9, 4, 7, 1, 5};
    for (int i = 0; i < 5; i++) {
        insert(heap, values[i]);
    }
 
    printf("Min : %d\n", getMin(heap));
    printf("Delete :");
    while (!isEmpty(heap)) {
        printf(" %d", deleteMin(heap));
    }
    printf("\n");
    printf("Empty : %d\n", isEmpty(heap));
    printf("Min(empty) : %d\n", getMin(heap));
 
    int a[] = {4, 3, 2, 6};
    int b[] = {1, 2, 3, 4, 5};
    printf("MergeCost 1 : %lld\n", mergeCost(a, 4));
    printf("MergeCost 2 : %lld\n", mergeCost(b, 5));
    printf("MergeCost 3 : %lld\n", mergeCost(NULL, 0));
 
    destroy(heap);
    return 0;
}
```
Figure 2: 테스트 코드 (test.c)

**실행 결과**
```
Min : 1
Delete : 1 4 5 7 9
Empty : 1
Min(empty) : -1
MergeCost 1 : 29
MergeCost 2 : 33
MergeCost 3 : 0
```
컴파일 예: `gcc -std=c11 test.c -o test`

## Problem 2 (Challenge ChatGPT) — 5점
ChatGPT 무료 버전(Instant)이 정확하게 답하기 어려운 자료구조 관련 문제와 정답을 각각 1개씩 작성하여 제출하기.

**제출 내용**
- **Problem**: ChatGPT에 입력할 문제
- **Answer**: 해당 문제의 정답 및 간단한 정답 근거 (1~2문장)

**문제 작성 조건**
- 문제는 유일한 정답이 존재하도록 작성해야 하며, 정답 여부를 객관적으로 판단할 수 있어야 함.
- 정답은 정수, YES/NO, 짧은 수열 등 단답형이어야 하며, ChatGPT가 최종 정답만 출력하도록 문제에 명시해야 함.

**평가 방법**
- 제출한 문제를 ChatGPT 무료 버전(Instant)과 GPT-4o-mini에 동일하게 3번 질문하여 평가함.
- 매번 새로운 채팅에서 동일한 문제를 입력하며, 추가적인 힌트나 질문은 제공하지 않음.
- 3번의 답변 중 ChatGPT 무료 버전(Instant)가 **한 번이라도 오답이 발생하면 5점(만점)**을 부여함.
- 3번의 답변 중 오직 GPT-4o-mini만  **한 번이라도 오답이 발생하면 3점**을 부여함.
- 3번 모두 정답을 제시하면 0점을 부여함.
- 제출한 정답이 잘못되었거나 문제의 조건이 모호하여 정답을 판단하기 어려운 경우 0점 처리함.
- 정답의 표현이나 출력 형식만 다르고 내용이 동일한 경우 정답으로 인정함.
