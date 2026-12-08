# LeetCode 2256 — Chênh lệch trung bình nhỏ nhất

Bài Daily ngày **2026-12-08**, độ khó **Medium**. [Đề gốc trên LeetCode](https://leetcode.com/problems/minimum-average-difference/)

## Hợp đồng và tiền điều kiện

Hàm C++17 `lab::Solution::minimumAverageDifference(std::vector<int>& nums)`
trả về chỉ số tính từ 0. Với mỗi chỉ số `i`, chia mảng ngay sau `nums[i]`,
làm tròn xuống trung bình của từng phần rồi lấy trị tuyệt đối của hiệu.
Chọn chỉ số nhỏ nhất trong các vị trí có chênh lệch thấp nhất. Phần bên
phải rỗng có trung bình bằng 0.

Hàm nhận mảng có từ 1 đến 100 000 phần tử, mỗi phần tử từ 0 đến 100 000.
Hàm giữ nguyên các phần tử đầu vào.

## Thuật toán

Tính tổng cả mảng một lần. Khi duyệt từ trái sang phải, cộng `nums[i]`
vào tổng tiền tố. Lúc này tiền tố có đúng `i + 1` phần tử, nên tổng
hậu tố bằng tổng cả mảng trừ tổng tiền tố. Chia mỗi tổng cho số phần tử
tương ứng, xử lý riêng hậu tố rỗng để tránh chia cho 0. Các tổng đều
không âm nên phép chia nguyên của C++ cho kết quả làm tròn xuống.

Sau khi xét mỗi vị trí, kết quả đang giữ là chỉ số sớm nhất có chênh lệch
nhỏ nhất trong các vị trí đã xét. Chênh lệch thấp hơn thay thế kết quả cũ.
Khi bằng nhau, chỉ số đã lưu đứng trước chỉ số hiện tại nên được giữ lại.
Sau lượt duyệt, tính chất này áp dụng cho toàn bộ mảng.

Tổng có thể lên tới 10 tỷ, vì vậy dùng `long long` và khởi tạo
`std::accumulate` bằng `0LL` để phép cộng dùng kiểu này ngay từ đầu.
Hai lượt duyệt tốn `O(n)` thời gian và `O(1)` bộ nhớ phụ.

## Ví dụ và kiểm thử

- Với `[1, 8, 5]`, các cặp trung bình lần lượt là `(1, 6)`, `(4, 5)`
  và `(4, 0)`. Chênh lệch nhỏ nhất bằng 1 tại chỉ số 1.
- Với `[0, 1]`, chênh lệch tại chỉ số 0 là 1. Ở chỉ số 1, trung bình
  của cả mảng làm tròn xuống 0, bằng trung bình của hậu tố rỗng. Kết quả là 1.
- Với `[2, 4, 3, 3]`, hai vị trí 1 và 2 đều cho chênh lệch 0.
  Kết quả là 1 vì vị trí này xuất hiện trước.

Bộ kiểm thử còn kiểm tra mảng một phần tử, mảng toàn số 0, ảnh hưởng của
việc làm tròn trước khi so sánh và mảng dài 100 000 phần tử có tổng vượt
giới hạn 32 bit. Từ thư mục gốc của repo, chạy riêng các ca trên bằng lệnh sau.

```sh
g++ -std=c++17 -DNDEBUG -Wall -Wextra -Werror -pedantic \
  lessons/leetcode-2256-minimum-average-difference/test.cpp -o /tmp/test-2256
/tmp/test-2256
```

## Bài tập

1. Tính tay các chênh lệch của `[1, 2, 1, 2]` và giải thích ảnh hưởng của
   phép chia nguyên lên chỉ số được chọn.
2. Viết bản đối chiếu `O(n²)` bằng cách tính lại hai tổng tại từng vị trí,
   rồi so sánh kết quả với thuật toán trên cho mọi mảng ngắn chứa các số từ 0 đến 3.
