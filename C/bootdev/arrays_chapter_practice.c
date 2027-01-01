// 第8章「配列」の練習: 6レッスン分
//
// 実行方法:
//   clang -std=c11 -Wall -Wextra arrays_chapter_practice.c -o arrays_practice
//   ./arrays_practice
//
// 「TODO」の部分を書いて、全部 PASS にしよう。
// (void)xxx; は「未使用」の警告を消すためだけの行。書き始めたら消してOK。
// boot.devの8章のL1-6までの解説(左半分)を読んだら答えられるような問題になっている。

#include <stddef.h>
#include <stdio.h>

// ===== 問題1: C Arrays (要素の書き換え) =====
// 本棚が6段ある。2段目を 15 冊、4段目を 8 冊、最後の段を 0 冊にする。
void update_shelves(int shelves[6]) {
  // TODO
  shelves[1] = 15;
  shelves[3] = 8;
  shelves[5] = 0;
}

// ===== 問題2: Array Length (要素の数) =====
// 今は「バイト数」を返している。「要素の数」を返すように直す。
// 数字を直接書かずに、sizeof を使って計算すること。
int count_temperatures(void) {
  double temperatures[] = {21.5, 19.0, 23.2, 18.7, 20.1};
  // 全体のbyte数から一つの要素のbyte数を割る。
  size_t temperatures_length = sizeof(temperatures) / sizeof(temperatures[0]);
  return temperatures_length;
  // return (int)(sizeof(temperatures)); // TODO: ここを直す(8byte*5で40になっている。)
}

// ===== 問題3: Out of Bounds (範囲チェック) =====
// index が範囲内なら、seats[index] に value を書き込んで 1 を返す。
// 範囲外 (マイナスも含む) なら、何も書き込まずに 0 を返す。
int set_seat(int *seats, int count, int index, int value) {
    // NOTE: 仮引数では、pointerで入ってきてるから、問題2のような形でbyte数を取っても要素数は取れない。
    // mainを見るとcountが要素数になっているからそれを活用する。

    // 「インデックスが 0 以上、かつ要素数（長さ）未満であるか」
    if(index >=0 && index < count){
        seats[index] = value;
        return 1;
    }else{
        return 0;
    }
}

// ===== 問題4: Iterating Over Arrays (ループ) =====
// pass_line 点以上の人数を返す。count が 0 なら 0 を返す。
int count_passed(const int *scores, int count, int pass_line) {
  // TODO
  (void)scores;
  (void)count;
  (void)pass_line;
  return -1;
}

// ===== 問題5: Arrays Decay to Pointers (配列がポインタになる) =====
// 配列全体のバイト数を返す。
// 注意: この中で sizeof(numbers) と書くと、配列ではなく
//       「ポインタ」の大きさになる。count を使って計算すること。
size_t array_bytes(const int *numbers, int count) {
  // TODO
  (void)numbers;
  (void)count;
  return 0;
}

// ===== 問題6: Pointer Arithmetic (ポインタ演算) =====
// [] を使わずに、*(p + i) の形で書くこと。
// target と同じ値の、最初の要素の「アドレス」を返す。
// 見つからなければ NULL を返す。
const int *find_number(const int *p, int count, int target) {
  // TODO
  (void)p;
  (void)count;
  (void)target;
  return NULL;
}

// ---------- ここから下はテスト。変更しなくてOK ----------

static int passed = 0;
static int failed = 0;

static void check(const char *name, int ok) {
  printf("%s  %s\n", ok ? "PASS" : "FAIL", name);
  if (ok) {
    passed++;
  } else {
    failed++;
  }
}

int main(void) {
  printf("count_temperatures の戻り値: %d\n", count_temperatures()); // 追加
  int s[6] = {1, 2, 3, 4, 5, 6};
  update_shelves(s);
  check("問題1: 2段目が15", s[1] == 15);
  check("問題1: 4段目が8", s[3] == 8);
  check("問題1: 最後の段が0", s[5] == 0);
  check("問題1: 他の段はそのまま", s[0] == 1 && s[2] == 3 && s[4] == 5);

  check("問題2: 要素の数は5", count_temperatures() == 5);

  int seats[3] = {1, 2, 3};
  check("問題3: 最後の席に書ける",
        set_seat(seats, 3, 2, 9) == 1 && seats[2] == 9);
  check("問題3: 先頭の席に書ける",
        set_seat(seats, 3, 0, 7) == 1 && seats[0] == 7);
  // 4要素の配列を「3席」として渡し、4つ目が壊れないかを見る
  int guard[4] = {1, 2, 3, 100};
  check("問題3: index == count は範囲外",
        set_seat(guard, 3, 3, 9) == 0 && guard[3] == 100);
  // 2つ目の要素から渡し、-1 の位置が壊れないかを見る
  int guard2[4] = {100, 1, 2, 3};
  check("問題3: マイナスは範囲外",
        set_seat(guard2 + 1, 3, -1, 9) == 0 && guard2[0] == 100);

  int scores[5] = {80, 59, 60, 100, 30};
  check("問題4: 60点以上は3人", count_passed(scores, 5, 60) == 3);
  check("問題4: 最初の2人だけ数える", count_passed(scores, 2, 60) == 1);
  check("問題4: 0人なら0", count_passed(scores, 0, 60) == 0);

  int numbers[10] = {0};
  check("問題5: 10要素のバイト数",
        array_bytes(numbers, 10) == sizeof(numbers));
  check("問題5: 3要素のバイト数",
        array_bytes(numbers, 3) == 3 * sizeof(int));

  int q[5] = {4, 8, 15, 8, 23};
  check("問題6: 最初の8のアドレス", find_number(q, 5, 8) == &q[1]);
  check("問題6: 最後の要素", find_number(q, 5, 23) == &q[4]);
  check("問題6: count より先は探さない", find_number(q, 3, 23) == NULL);

  printf("\n%d 個成功 / %d 個失敗\n", passed, failed);
  return failed == 0 ? 0 : 1;
}
