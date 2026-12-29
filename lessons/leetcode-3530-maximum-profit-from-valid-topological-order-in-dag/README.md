# LeetCode 3530 — Tối đa hóa lợi nhuận theo thứ tự tô pô trong DAG

- [Đề gốc trên LeetCode](https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/) · Daily **2026-12-29** · **Hard**
- C++17, giao diện `lab::Solution::maxProfit(n, edges, score)`, trả về `int`.

## Hợp đồng và tiền điều kiện

Xếp mỗi đỉnh đúng một lần sao cho với mỗi cạnh `[u, v]`, đỉnh `u` đứng
trước `v`. Đỉnh `v` ở vị trí `k` (đếm từ 1) đóng góp `k * score[v]`.
Hàm trả về tổng lớn nhất và giữ nguyên hai mảng đầu vào.

- `1 <= n == score.size() <= 22`, mỗi điểm từ 1 đến 100.000.
- Đồ thị có hướng không chu trình (DAG), từ 0 đến `n(n-1)/2` cạnh.
  Mỗi cạnh nối hai đỉnh khác nhau thuộc `0..n-1`, không có cạnh trùng.

## Ví dụ và bẫy tham lam

Với `n = 3`, `edges = {{2, 0}}`, `score = {1, 4, 5}`, ban đầu chỉ
có thể chọn đỉnh 1 hoặc 2. Ta có đúng ba thứ tự hợp lệ.

| Thứ tự | Lợi nhuận |
| --- | --- |
| 1, 2, 0 | 4 + 10 + 3 = 17 |
| 2, 1, 0 | 5 + 8 + 3 = 16 |
| 2, 0, 1 | 5 + 2 + 12 = **19** |

Chọn đỉnh có điểm nhỏ nhất đang sẵn sàng sẽ lấy đỉnh 1 trước và chỉ
đạt 17. Chọn đỉnh 2 trước cho phép xử lý đỉnh 0 ngay sau đó, dành
hệ số 3 cho đỉnh 1.

Nếu bỏ hết cạnh, chẳng hạn `n = 4`, `score = {7, 2, 2, 4}`, có thể
xếp điểm tăng dần. Thứ tự `1, 2, 3, 0` cho `2 + 4 + 12 + 28 = 46`.
Đổi chỗ hai đỉnh cùng điểm vẫn cho cùng tổng.

## Quy hoạch động trên tập đỉnh

Bit thứ `v` của `mask` bằng 1 khi đã xử lý đỉnh `v`. Hai tiền tố có
cùng tập đỉnh đã xử lý sẽ có cùng lựa chọn tiếp theo và cùng hệ số
vị trí. Vì vậy chỉ cần giữ lợi nhuận lớn nhất của chúng trong `dp[mask]`.

1. Gom các đỉnh có cạnh đi vào `v` thành mặt nạ `required[v]`.
2. Đặt `dp[0] = 0`. Giá trị `-1` đánh dấu tập chưa đạt được vì mọi
   đóng góp đều dương.
3. Duyệt `mask` tăng dần, bỏ qua tập chưa đạt được. Vị trí tiếp theo
   là `k = số bit 1 của mask + 1`.
4. Với mỗi đỉnh `v` chưa chọn, kiểm tra
   `(mask & required[v]) == required[v]`. Nếu đủ mọi đỉnh đi trước,
   đặt `next = mask | (1u << v)` và cập nhật
   `dp[next] = max(dp[next], dp[mask] + k * score[v])`.

### Vì sao đúng?

Tiền tố rỗng có tổng đúng bằng 0. Mỗi bước chỉ thêm một đỉnh khi mọi
cạnh đi vào nó đã được thỏa mãn, nên luôn tạo ra tiền tố hợp lệ.
Ngược lại, bỏ đỉnh cuối của bất kỳ tiền tố hợp lệ nào cũng cho một
trạng thái nhỏ hơn về giá trị mặt nạ, đã được xét trước đó. Thuật toán
sẽ thử thêm lại chính đỉnh này với đúng hệ số vị trí. Theo quy nạp,
phép lấy cực đại giữ được giá trị tối ưu cho từng tập. DAG luôn có
thứ tự tô pô nên ô cuối cùng chứa đáp án cho toàn bộ đồ thị.

### Chi phí

Với `m` cạnh, thời gian là `O(m + n * 2^n)`, bộ nhớ phụ là
`O(n + 2^n)`. Khi `n = 22`, bảng có 4.194.304 ô, chiếm 16 MiB với
`int` 32 bit. Tổng lớn nhất là `100000 * 22 * 23 / 2 = 25300000`,
vừa trong kiểu này.

## Chạy ví dụ và kiểm thử

Từ thư mục bài học, chạy các ví dụ trên cùng bộ kiểm thử độc lập.

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lab-3530
/tmp/lab-3530
```

Chương trình trả mã 0 khi đúng, in sai lệch và trả mã 1 khi thất bại.
Ngoài hai ví dụ và trường hợp một đỉnh, bộ kiểm thử dùng ba cách đối chiếu.

- Xét cả 64 tập con của 6 cạnh xuôi theo thứ tự `2, 0, 3, 1`. Với
  mỗi đồ thị, thử cả 24 hoán vị vị trí, loại những hoán vị vi phạm cạnh
  rồi lấy tổng lớn nhất để so với kết quả quy hoạch động.
- Với 22 đỉnh và đủ 231 cạnh từ nhãn lớn đến nhãn nhỏ, thứ tự bị ép.
  Điểm tại vị trí `k` là `23-k`, nên tổng `k * (23-k)` từ 1 đến 22 là 2.024.
- Với 22 đỉnh độc lập cùng đạt 100.000 điểm, mọi tập đều có thể xuất
  hiện và mọi thứ tự đều đạt cận trên 25.300.000.

## Bài tập

1. Lưu thêm thông tin gì để khôi phục một thứ tự đạt lợi nhuận tối đa?
2. Chứng minh bằng cách đổi chỗ hai đỉnh kề nhau rằng khi không có
   cạnh, xếp điểm tăng dần luôn tối ưu.
