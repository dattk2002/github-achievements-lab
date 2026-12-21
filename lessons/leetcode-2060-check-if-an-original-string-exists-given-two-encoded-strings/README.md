# LeetCode 2060 — Hai mã có thể cùng biểu diễn một chuỗi không?

[Đề gốc trên LeetCode](https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/)
Ngày nguồn (`source_date`) **2026-12-21**. Độ khó **Hard**.

## Hợp đồng

`bool lab::Solution::possiblyEquals(std::string s1, std::string s2)` trả về
`true` nếu có ít nhất một chuỗi chữ thường tiếng Anh sinh ra cả hai mã.
Mỗi lần mã hóa có thể chia chuỗi theo cách riêng, giữ nguyên từng đoạn
hoặc thay đoạn không rỗng bằng độ dài của nó.

Mỗi mã dài từ 1 đến 40 ký tự, chỉ chứa `a`–`z` và `1`–`9`, với tối đa
ba chữ số liên tiếp. Hàm giả định đầu vào thỏa các điều kiện này.

## Ví dụ

- `2m1` và `1x2` cho kết quả `true`. Chuỗi `axme` thỏa cả hai vì chữ
  `x` ở vị trí thứ hai và chữ `m` ở vị trí thứ ba.
- `2m1` và `1xn1` cho kết quả `false`. Cả hai đều dài bốn sau khi
  giải mã, nhưng vị trí thứ ba phải đồng thời là `m` và `n`.
- `231` và `6` cho kết quả `true`. Tách thành `2 + 3 + 1` cho phép
  che sáu chữ cái. Các cách đọc còn lại là `23 + 1`, `2 + 31` và `231`.

## Thuật toán

Duyệt sâu từ trạng thái `(0, 0, 0)`. Trong `(i, j, gap)`, hai chỉ số
trỏ đến ký tự chưa đọc tiếp theo của mỗi mã. `gap` bằng độ dài đã
giải mã bên trái trừ độ dài đã giải mã bên phải. Phần đã ghép luôn
tương thích. Phần dư của bên dài hơn chỉ gồm các vị trí tùy ý do số
tạo ra, nên chỉ cần lưu số lượng.

1. Khi `gap == 0`, nếu hai bên đều là chữ, chỉ đi tiếp khi chúng giống
   nhau và tăng cả hai chỉ số. Nếu gặp số, có thể đọc số ở một trong
   hai bên có chữ số.
2. Khi `gap > 0`, chỉ đọc bên phải. Một chữ sẽ lấp một vị trí dư,
   giảm `gap` đi 1. Một số `v` làm `gap` giảm đi `v`, có thể đổi dấu.
3. Khi `gap < 0`, chỉ đọc bên trái, cộng 1 cho một chữ hoặc cộng `v`
   cho một số. Quy tắc cộng bên trái, trừ bên phải cũng áp dụng khi
   bắt đầu đọc số từ `gap == 0`.

Mỗi lần đọc số, thử mọi tiền tố không rỗng của dãy chữ số hiện tại.
Chẳng hạn với `231`, bước đầu thử `2`, `23` và `231`. Nếu chọn `2`,
phần `31` vẫn còn cho lần đọc sau.

Với `2m1` và `1x2`, đọc `2` bên trái rồi `1` bên phải đưa độ lệch
từ 0 lên 2 rồi về 1. Chữ `x` lấp chỗ dư cuối cùng. Đọc `2` bên phải
đưa độ lệch xuống −2, sau đó `m` và `1` bên trái đưa nó về 0.

## Vì sao đúng?

Khi có phần dư, ký tự tiếp theo của bên ngắn hơn phải ghép với phần
dư trước khi có thể gặp ký tự mới của bên dài hơn. Vì vậy có thể hoãn
đọc bên dài hơn mà vẫn giữ mọi cách ghép hợp lệ. Nếu một số vượt quá
phần dư, các vị trí mới còn lại cũng đều tùy ý. Khi hai bên ngang
nhau, hai chữ cố định phải trùng nhau. Các bước này duy trì điều kiện
tương thích và việc thử mọi tiền tố số bao phủ mọi cách chia đoạn.

Mỗi bước tăng ít nhất một chỉ số. Khi cả hai mã đã hết, chỉ chấp nhận
nếu `gap == 0`. Nếu một bên hết trước, bên kia vẫn có thể lấp phần dư.
Lưu các trạng thái đã thử hết mà thất bại để tránh tính lại. Một nhánh
thành công kết thúc ngay toàn bộ phép tìm kiếm.

## Độ phức tạp

Một số lớn nhất là 999. Vì chỉ bên ngắn hơn được đọc tiếp khi có
độ lệch, mỗi số mới hoặc thu hẹp khoảng cách hoặc vượt qua bên kia
tối đa 999 vị trí. Do đó `-999 <= gap <= 999` dù chuỗi gốc có thể dài
hơn nhiều.

Gọi `n, m` là độ dài hai mã và `D = 1999` là số giá trị độ lệch.
Mỗi trạng thái thử tối đa ba tiền tố số mỗi bên và số bước ghép chữ
hằng số. Thời gian xấu nhất là **O(nmD)**, bảng ghi nhớ dùng
**O(nmD) bit** và ngăn xếp đệ quy dùng **O(n + m)** khung gọi.

## Chạy và kiểm thử

Từ thư mục bài học, chạy các ví dụ và bộ kiểm thử bằng lệnh sau.

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lab-2060
/tmp/lab-2060
```

Bộ kiểm thử kiểm tra mã một ký tự, độ dài 40, số 999, các chữ xung
đột và nhiều cụm số liên tiếp xen kẽ chữ. Để đối chiếu độc lập với
`231m2`, chương trình đặt một chữ `m` ở từng vị trí trong các chuỗi
toàn chữ `x` dài từ 1 đến 40. Trước `m` phải có 6, 24 hoặc 33 chữ
(vì 231 vượt giới hạn chuỗi thử), sau nó phải có đúng hai chữ.
Mỗi trường hợp được thử theo cả hai thứ tự. Khi sai, chương trình
in đầu vào, kết quả mong đợi, kết quả thực tế và thoát với mã khác 0.

## Bài tập

1. Tìm hai mã chỉ gồm chữ số có cùng tổng các chữ số nhưng khác độ dài
   mã. Giải thích vì sao chúng luôn có thể biểu diễn cùng một chuỗi.
2. Sửa thuật toán để lưu một lựa chọn thành công tại mỗi bước và dựng
   một chuỗi gốc cụ thể. Khi cả hai bên đều che một vị trí, nên điền gì?
