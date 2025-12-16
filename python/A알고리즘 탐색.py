import queue
import time

# 상태를 나타내는 클래스, f(n) 값을 저장한다.
class State:
    def __init__(self, board, goal, depth=0):
        self.board = board
        self.depth = depth
        self.goal = goal

    def get_new_board(self, i1, i2, depth):
        new_board = self.board[:]
        new_board[i1], new_board[i2] = new_board[i2], new_board[i1]
        return State(new_board, self.goal, depth)

    def expand(self, moves):
        result = []
        i = self.board.index(0)

        if i not in [0, 3, 6]:
            result.append(self.get_new_board(i, i-1, moves))
        if i not in [0, 1, 2]:
            result.append(self.get_new_board(i, i-3, moves))
        if i not in [2, 5, 8]:
            result.append(self.get_new_board(i, i+1, moves))
        if i not in [6, 7, 8]:
            result.append(self.get_new_board(i, i+3, moves))

        return result

    def f(self):
        return self.h() + self.g()

    def h(self):
        score = 0
        for i in range(9):
            if self.board[i] != 0 and self.board[i] != self.goal[i]:
                score += 1
        return score

    def g(self):
        return self.depth

    def __eq__(self, other):
        return self.board == other.board

    def __ne__(self, other):
        return self.board != other.board

    def __lt__(self, other):
        return self.f() < other.f()

    def __gt__(self, other):
        return self.f() > other.f()

    def __str__(self):
        return (
            f"f(n)={self.f()} h(n)={self.h()} g(n)={self.g()}\n"
            + str(self.board[0:3]) + "\n"
            + str(self.board[3:6]) + "\n"
            + str(self.board[6:9]) + "\n"
        )


# 초기 설정

puzzle = [
    2, 8, 3,
    1, 6, 4,
    7, 0, 5
]

goal = [
    1, 2, 3,
    8, 0, 4,
    7, 6, 5
]

open_queue = queue.PriorityQueue()
open_queue.put(State(puzzle, goal))

closed_queue = []

# 분석용 변수
expanded_count = 0      # 확장한 노드 수
generated_count = 0     # 생성한 노드 수
peak_open_size = 1      # 최대 open 크기

start_time = time.perf_counter()

# 탐색 시작

while not open_queue.empty():
    current = open_queue.get()
    expanded_count += 1

    if current.board == goal:
        end_time = time.perf_counter()
        print("탐색 성공")
        print("해 깊이:", current.depth)
        break

    depth = current.depth + 1

    for state in current.expand(depth):
        generated_count += 1
        if state not in closed_queue and state not in open_queue.queue:
            open_queue.put(state)

    closed_queue.append(current)

    # 최대 open 크기 갱신
    if open_queue.qsize() > peak_open_size:
        peak_open_size = open_queue.qsize()

else:
    end_time = time.perf_counter()
    print("탐색 실패")

# 분석 결과 출력 

print("\n탐색 분석 결과")
print("실행 시간 (초):", end_time - start_time)
print("확장한 노드 수:", expanded_count)
print("생성한 노드 수:", generated_count)
print("closed 크기:", len(closed_queue))
print("최대 open 크기:", peak_open_size)
