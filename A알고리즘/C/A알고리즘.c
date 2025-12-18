#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 9

typedef struct {
    int board[BOARD_SIZE];
    int depth;
} State;

//목표 상태(교재 코드의 goal)
static const int GOAL[BOARD_SIZE] = {
    1, 2, 3,
    8, 0, 4,
    7, 6, 5
};

// 시간 측정
static double now_sec(void) {
    // C11 표준 clock() 사용 (환경마다 정밀도 차이 있음)
    // Linux면 clock_gettime(CLOCK_MONOTONIC)로 바꿔도 됨.
    return (double)clock() / (double)CLOCKS_PER_SEC;
}

// 상태 비교 
static int state_equal(const State* a, const State* b) {
    return memcmp(a->board, b->board, sizeof(int) * BOARD_SIZE) == 0;
}

static int h(const State* s) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (s->board[i] != 0 && s->board[i] != GOAL[i]) {
            score++;
        }
    }
    return score;
}

static int f(const State* s) {
    return s->depth + h(s);
}

static void print_state(const State* s) {
    printf("f(n)=%d h(n)=%d g(n)=%d\n", f(s), h(s), s->depth);
    printf("[%d, %d, %d]\n", s->board[0], s->board[1], s->board[2]);
    printf("[%d, %d, %d]\n", s->board[3], s->board[4], s->board[5]);
    printf("[%d, %d, %d]\n", s->board[6], s->board[7], s->board[8]);
}

static State get_new_board(const State* cur, int i1, int i2, int depth) {
    State next = *cur;
    next.depth = depth;
    int tmp = next.board[i1];
    next.board[i1] = next.board[i2];
    next.board[i2] = tmp;
    return next;
}

static int expand(const State* cur, int moves, State out_children[4]) {
    int count = 0;

    // 빈칸(0)의 위치 찾기
    int zero_idx = -1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (cur->board[i] == 0) { zero_idx = i; break; }
    }


    if (!(zero_idx == 0 || zero_idx == 3 || zero_idx == 6)) {
        out_children[count++] = get_new_board(cur, zero_idx, zero_idx - 1, moves);
    }

    if (!(zero_idx == 0 || zero_idx == 1 || zero_idx == 2)) {
        out_children[count++] = get_new_board(cur, zero_idx, zero_idx - 3, moves);
    }

    if (!(zero_idx == 2 || zero_idx == 5 || zero_idx == 8)) {
        out_children[count++] = get_new_board(cur, zero_idx, zero_idx + 1, moves);
    }

    if (!(zero_idx == 6 || zero_idx == 7 || zero_idx == 8)) {
        out_children[count++] = get_new_board(cur, zero_idx, zero_idx + 3, moves);
    }

    return count;
}


typedef struct {
    State* data;
    int size;
    int cap;
} MinHeap;

static void heap_init(MinHeap* hq, int cap) {
    hq->data = (State*)malloc(sizeof(State) * cap);
    hq->size = 0;
    hq->cap = cap;
}

static void heap_free(MinHeap* hq) {
    free(hq->data);
    hq->data = NULL;
    hq->size = 0;
    hq->cap = 0;
}

static void heap_ensure(MinHeap* hq) {
    if (hq->size < hq->cap) return;
    hq->cap *= 2;
    hq->data = (State*)realloc(hq->data, sizeof(State) * hq->cap);
}

static int heap_less(const State* a, const State* b) {
    // Python의 PriorityQueue는 __lt__ 기반 -> f가 작은 게 우선
    // 동점 처리: f 같으면 h 작은 것 우선
    int fa = f(a), fb = f(b);
    if (fa != fb) return fa < fb;
    return h(a) < h(b);
}

static void heap_swap(State* a, State* b) {
    State t = *a; *a = *b; *b = t;
}

static void heap_push(MinHeap* hq, State s) {
    heap_ensure(hq);
    int i = hq->size++;
    hq->data[i] = s;

    while (i > 0) {
        int p = (i - 1) / 2;
        if (!heap_less(&hq->data[i], &hq->data[p])) break;
        heap_swap(&hq->data[i], &hq->data[p]);
        i = p;
    }
}

static State heap_pop(MinHeap* hq) {
    State top = hq->data[0];
    hq->data[0] = hq->data[--hq->size];

    int i = 0;
    while (1) {
        int l = i * 2 + 1;
        int r = i * 2 + 2;
        int smallest = i;

        if (l < hq->size && heap_less(&hq->data[l], &hq->data[smallest])) smallest = l;
        if (r < hq->size && heap_less(&hq->data[r], &hq->data[smallest])) smallest = r;
        if (smallest == i) break;

        heap_swap(&hq->data[i], &hq->data[smallest]);
        i = smallest;
    }
    return top;
}

static int heap_contains(const MinHeap* hq, const State* s) {
    // Python 코드의 state not in open_queue.queue 와 동일한 선형 검사
    for (int i = 0; i < hq->size; i++) {
        if (state_equal(&hq->data[i], s)) return 1;
    }
    return 0;
}

// closed 리스트(선형 배열)

typedef struct {
    State* data;
    int size;
    int cap;
} StateList;

static void list_init(StateList* lst, int cap) {
    lst->data = (State*)malloc(sizeof(State) * cap);
    lst->size = 0;
    lst->cap = cap;
}

static void list_free(StateList* lst) {
    free(lst->data);
    lst->data = NULL;
    lst->size = 0;
    lst->cap = 0;
}

static void list_ensure(StateList* lst) {
    if (lst->size < lst->cap) return;
    lst->cap *= 2;
    lst->data = (State*)realloc(lst->data, sizeof(State) * lst->cap);
}

static void list_append(StateList* lst, State s) {
    list_ensure(lst);
    lst->data[lst->size++] = s;
}

static int list_contains(const StateList* lst, const State* s) {
    // Python 코드의 state not in closed_queue 와 동일한 선형 검사
    for (int i = 0; i < lst->size; i++) {
        if (state_equal(&lst->data[i], s)) return 1;
    }
    return 0;
}

// main

int main(void) {
    // 초기 상태(교재 코드의 puzzle)
    State start = { {
        2, 8, 3,
        1, 6, 4,
        7, 0, 5
    }, 0 };

    MinHeap open;
    StateList closed;

    heap_init(&open, 1024);
    list_init(&closed, 1024);

    // 분석용 변수
    long long expanded_count = 0;   // 확장(=pop) 횟수
    long long generated_count = 0;  // 생성(=expand로 나온 자식 총수)
    int peak_open_size = 1;

    double t0 = now_sec();

    heap_push(&open, start);

    int found = 0;
    State goal_state = start; 
    for (int i = 0; i < BOARD_SIZE; i++) goal_state.board[i] = GOAL[i];

    while (open.size > 0) {
        State current = heap_pop(&open);
        expanded_count++;

        if (memcmp(current.board, GOAL, sizeof(int) * BOARD_SIZE) == 0) {
            found = 1;
            double t1 = now_sec();
            printf("탐색 성공\n");
            printf("해 깊이: %d\n", current.depth);

            printf("\n 탐색 분석 결과 \n");
            printf("실행 시간 (초): %.6f\n", (t1 - t0));
            printf("확장한 노드 수: %lld\n", expanded_count);
            printf("생성한 노드 수: %lld\n", generated_count);
            printf("closed 크기: %d\n", closed.size);
            printf("최대 open 크기: %d\n", peak_open_size);

            heap_free(&open);
            list_free(&closed);
            return 0;
        }

        int depth = current.depth + 1;

        State children[4];
        int child_n = expand(&current, depth, children);

        for (int k = 0; k < child_n; k++) {
            generated_count++;

            if (!list_contains(&closed, &children[k]) && !heap_contains(&open, &children[k])) {
                heap_push(&open, children[k]);
            }
        }

        list_append(&closed, current);

        if (open.size > peak_open_size) peak_open_size = open.size;
    }

    // 실패
    {
        double t1 = now_sec();
        printf("탐색 실패\n");
        printf("\n===== 탐색 분석 결과 =====\n");
        printf("실행 시간 (초): %.6f\n", (t1 - t0));
        printf("확장한 노드 수: %lld\n", expanded_count);
        printf("생성한 노드 수: %lld\n", generated_count);
        printf("closed 크기: %d\n", closed.size);
        printf("최대 open 크기: %d\n", peak_open_size);
    }

    heap_free(&open);
    list_free(&closed);
    return 0;
}
