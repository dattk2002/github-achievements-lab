# LeetCode 3545 — Xóa ít nhất để còn tối đa k chữ cái khác nhau

[Đề gốc trên LeetCode](https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/) · Daily 2026-12-22 · Độ khó **Easy**

## Hợp đồng

`int lab::Solution::minDeletion(std::string s, int k)` trả về số vị trí ít nhất
cần xóa để chuỗi còn tối đa `k` chữ cái khác nhau. Mỗi lần xóa chỉ bỏ một
ký tự. Hàm nhận chuỗi theo giá trị và giả định `1 <= s.size() <= 16`,
`1 <= k <= 16`, mọi ký tự đều thuộc khoảng `a` đến `z`.

## Ví dụ

Trong `"banana"`, chữ `a` xuất hiện 3 lần, `n` xuất hiện 2 lần và `b` xuất hiện
1 lần. Với `k = 2`, chỉ cần xóa `b` để còn `"anana"`. Với `k = 1`, giữ cả ba
chữ `a` và xóa ba ký tự còn lại.

| Chuỗi | k | Số lần xóa | Lý do |
|---|---:|---:|---|
| `"coco"` | 2 | 0 | Đã có đúng hai chữ cái khác nhau. |
| `"pepper"` | 16 | 0 | Giới hạn lớn hơn cả độ dài chuỗi. |
| `"wxyzwxyz"` | 2 | 4 | Chọn hai chữ cái bất kỳ để giữ, mỗi chữ xuất hiện hai lần. |

## Vì sao giữ các chữ cái xuất hiện nhiều nhất?

Nếu một chữ cái vẫn còn trong chuỗi, ta có thể khôi phục mọi lần xuất hiện
đã xóa của nó mà không tăng số chữ cái khác nhau. Vì thế, trong phương án
tối ưu, mỗi chữ cái được giữ trọn hoặc xóa hết.

Giả sử ta giữ một chữ xuất hiện `p` lần nhưng bỏ một chữ xuất hiện `q > p`
lần. Đổi hai lựa chọn này giúp giảm `q - p` lần xóa mà vẫn giữ nguyên số
chữ cái khác nhau. Do đó, khi có hơn `k` nhóm, giữ `k` nhóm lớn nhất là tối ưu.
Các nhóm bằng nhau có thể đổi chỗ mà không ảnh hưởng kết quả.

1. Đếm số lần xuất hiện của từng chữ cái trong mảng 26 phần tử.
2. Sắp xếp mảng tăng dần. Dành `k` phần tử cuối cho các nhóm được giữ.
3. Cộng `26 - k` phần tử đầu để tính số lần xóa. Nếu có tối đa `k` chữ cái
   khác nhau thì mọi phần tử trong phần này đều bằng 0.

Với `n = s.size()` và bảng chữ cái kích thước `A`, thời gian là
`O(n + A log A)`. Vì `A = 26` cố định, thời gian là `O(n)` và bộ nhớ phụ
là `O(1)` ngoài chuỗi đầu vào. Nếu truyền một chuỗi có sẵn theo giá trị,
bản sao tham số có thể tốn thêm `O(n)` bộ nhớ.

## Chạy ví dụ và kiểm thử

Từ thư mục bài học, chạy các ví dụ trên cùng bộ kiểm thử bằng lệnh sau.

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lab-3545
/tmp/lab-3545
```

Các ca cố định bao gồm chuỗi dài 1 và 16, một chữ lặp lại, 16 chữ khác nhau,
tần suất bằng nhau và hai biên của `k`. Để kiểm tra độc lập, bộ thử sinh mọi
chuỗi dài từ 1 đến 6 trên tập `{a, m, z}` với từng `k` từ 1 đến 4. Với mỗi
đầu vào, bộ thử duyệt mọi tập vị trí được giữ, đếm số chữ cái khác nhau
và lấy số lần xóa nhỏ nhất trong các cách hợp lệ. Nếu kết quả lệch, chương
trình in đầu vào, kết quả mong đợi và kết quả thực tế rồi trả mã 1.
Khi mọi ca đều đúng, chương trình trả mã 0.

## Bài tập

1. Với `"mississippi"` và `k = 2`, hãy tính số lần xóa và viết chuỗi còn lại.
2. Nếu mỗi chữ cái có chi phí xóa riêng cho mỗi lần xuất hiện, cần sắp xếp
   các nhóm theo đại lượng nào? Hãy chứng minh bằng cách đổi hai nhóm.
