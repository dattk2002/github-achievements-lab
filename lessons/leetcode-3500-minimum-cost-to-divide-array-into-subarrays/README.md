# LeetCode 3500 — Chia mảng sao cho tổng chi phí nhỏ nhất

[Đề gốc trên LeetCode](https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/) · Daily 2026-12-18 · Độ khó **Hard**

## Hợp đồng

`lab::Solution::minimumCost(std::vector<int>& nums, std::vector<int>& cost, int k)`
trả về `long long` và giữ nguyên hai mảng. Hàm giả định
`1 <= nums.size() == cost.size() <= 1000` và mọi phần tử của hai mảng
cũng như `k` đều thuộc đoạn `[1, 1000]`.

Chia toàn bộ mảng thành các đoạn liên tiếp, không rỗng và không chồng lấn.
Gọi `P[r]` và `W[r]` là tổng của `r` phần tử đầu trong `nums` và `cost`.
Đoạn thứ `i` (đếm từ 1) chiếm các chỉ số `[l, r)` và đóng góp
`(P[r] + k * i) * (W[r] - W[l])`. Cần tìm tổng nhỏ nhất.
Lưu ý rằng `P[r]` vẫn tính cả các phần tử đứng trước `l`.

## Ví dụ tính tay

Với `nums = [2, 5, 1]`, `cost = [3, 1, 4]` và `k = 2`, ta có bốn cách chia.

| Các đoạn | Chi phí | Tổng |
| --- | --- | ---: |
| `[2, 5, 1]` | (8 + 2) × 8 | 80 |
| `[2] [5, 1]` | (2 + 2) × 3 + (8 + 4) × 5 | **72** |
| `[2, 5] [1]` | (7 + 2) × 4 + (8 + 4) × 4 | 84 |
| `[2] [5] [1]` | 4 × 3 + 11 × 1 + 14 × 4 | 79 |

Nếu tăng `k` lên 1000, giữ nguyên cả mảng thành một đoạn là tối ưu,
với chi phí `1008 × 8 = 8064`.

## Vì sao có thể bỏ số thứ tự đoạn?

Mỗi lần bắt đầu một đoạn tại `l`, mọi phần tử từ `l` đến cuối mảng
đều tăng số thứ tự đoạn thêm một. Ta thu trước khoản
`k * (W[n] - W[l])` cho toàn bộ phần đuôi ấy, kể cả khi `l = 0`.
Một phần tử thuộc đoạn thứ `i` nằm trong đúng `i` phần đuôi như vậy,
nên tổng phụ phí của nó chính xác bằng `k * i * cost[j]` với `j` là chỉ số phần tử.

Trong cách chia tối ưu ở trên, hai lần bắt đầu đoạn thu `2 × 8 + 2 × 5 = 26`.
Phần còn lại là `2 × 3 + 8 × 5 = 46`, cho cùng kết quả 72.

Gọi `dp[r]` là chi phí nhỏ nhất khi đã chia xong `[0, r)` và đã thu trước
mọi phụ phí do các đoạn đó tạo ra, kể cả phần áp dụng cho các chỉ số từ
`r` trở đi. Đặt `dp[0] = 0`. Duyệt `r` từ 1 đến `n` và thử mọi đầu đoạn cuối.

```text
dp[r] = min (dp[l] + P[r] * (W[r] - W[l]) + k * (W[n] - W[l]))
        0 <= l < r
```

Với `l` cố định, hai khoản cộng thêm chỉ phụ thuộc vào hai đầu đoạn và dữ liệu.
Do đó có thể dùng cách chia tốt nhất của `[0, l)` mà không làm thay đổi hai khoản này.
Mọi cách chia đều có một đoạn cuối và mỗi lựa chọn `l < r` đều tạo ra một đoạn hợp lệ.
Theo quy nạp, công thức tìm đúng giá trị tối ưu tại từng `r`. Khi `r = n`,
mọi khoản thu trước đều đã được tính đúng cho toàn mảng, nên đáp án là `dp[n]`.

Có `n(n+1)/2` cặp đầu cuối, mỗi cặp cần thời gian hằng số nhờ tổng tiền tố.
Thời gian **O(n²)**, bộ nhớ **O(n)**. Hệ số mỗi đoạn tối đa là 2 triệu
và tổng trọng số tối đa là 1 triệu. Tổng chi phí có thể vượt 32 bit nhưng
không vượt `2 × 10^12`, nên dùng `long long` ngay từ phép nhân.

## Chạy và kiểm tra

Chạy từ thư mục bài học. Chương trình kết thúc với mã 0 nếu mọi ca đều đúng.

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lab3500
/tmp/lab3500
```

- Các ca tính tay kiểm tra một phần tử, hai cách chia đồng hạng, giữ nguyên
  mảng, cắt một lần và tách từng phần tử.
- Với 900 bộ dữ liệu có hạt giống cố định và `n <= 9`, chương trình thử đủ
  `2^(n-1)` cách đặt vết cắt rồi tính trực tiếp theo số thứ tự đoạn.
  Phép đối chiếu này độc lập với công thức quy hoạch động.
- Khi cả hai mảng có 1000 phần tử đều bằng 1000 và `k = 1`, mỗi vết cắt mới
  giảm phần chi phí cơ sở ít nhất `1000 × 1000` và tăng phụ phí tối đa
  `999 × 1000`. Vì thế tách hết là tối ưu. Đoạn thứ `i` tốn
  `1001 × i × 1000`, cho tổng `501000500000`.

## Bài tập

1. Với hai phần tử, hãy tìm điều kiện để cắt và không cắt có cùng chi phí.
2. Lưu lại chỉ số `l` tốt nhất tại mỗi `r` rồi truy vết một cách chia tối ưu.
   Nếu nhiều cách cùng chi phí, hãy ưu tiên cách có ít đoạn nhất.
