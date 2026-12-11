# LeetCode 3983 — Dãy con sau tối đa một lần thay ký tự

Ngày nguồn (`source_date`) **2026-12-11**. Độ khó **Medium**.
[Đề bài gốc trên LeetCode](https://leetcode.com/problems/subsequence-after-one-replacement/)

## Hợp đồng

`bool lab::Solution::canMakeSubsequence(std::string s, std::string t)`
kiểm tra xem có thể chọn `s.size()` vị trí tăng dần trong `t` sao cho
chuỗi thu được khác `s` ở tối đa một vị trí hay không. Nếu có đúng một
vị trí khác nhau, thay ký tự tương ứng trong `s` bằng ký tự đã chọn từ
`t`. Không cần thay khi hai chuỗi trùng nhau.

Mỗi chuỗi có từ 1 đến 100.000 ký tự, đều thuộc bảng chữ cái tiếng Anh
viết thường. Nếu `s` dài hơn `t`, trả về `false` vì phép thay giữ nguyên
độ dài của `s`.

## Thuật toán và tính đúng đắn

Duyệt `t` từ trái sang phải. Với phần `t` đã duyệt, giữ hai độ dài tiền
tố lớn nhất của `s` có thể ghép được.

- `exact` cho phép đúng 0 lần thay.
- `one_allowed` cho phép tối đa 1 lần thay.

Cả hai bắt đầu từ 0 vì chưa chọn ký tự nào trong `t`. Khi đọc ký tự
mới, có thể bỏ qua nó và giữ nguyên độ dài. Với mỗi trạng thái, nếu nó
trùng ký tự kế tiếp trong `s`, tăng độ dài trạng thái đó thêm 1. Ngoài
ra, nối ký tự mới vào tiền tố khớp chính xác cũ luôn cho độ dài
`exact + 1` hợp lệ với tối đa một lần thay. Lấy giá trị lớn nhất trong
các khả năng của `one_allowed`. Dùng `exact` trước khi cập nhật để mỗi
vị trí trong `t` chỉ được dùng một lần.

Để thấy vì sao chỉ cần giữ độ dài lớn nhất, xét một cách ghép có dùng
ký tự mới. Bỏ ký tự mới đi thì phần còn lại phải ghép được từ phần
`t` đã duyệt. Nếu phần còn lại ngắn hơn giá trị lớn nhất của trạng
thái xuất phát, nối thêm một ký tự cũng chỉ đạt tối đa giá trị đó.
Vì thế chỉ cần xét việc nối dài từ hai giá trị lớn nhất cũ. Các
chuyển trạng thái trên bao gồm cả trường hợp ký tự mới trùng và
trường hợp cần một lần thay, nên hai giá trị tiếp tục đúng sau mỗi
bước. Trả về `true` khi `one_allowed` đạt `s.size()` và trả về
`false` nếu duyệt hết mà chưa đạt.

Lượt duyệt tốn **O(|t|)** thời gian trong trường hợp xấu nhất và
**O(1)** bộ nhớ phụ. Khi truyền hai biến chuỗi theo giá trị, việc sao
chép đối số tốn thêm **O(|s| + |t|)** thời gian và bộ nhớ.

## Ví dụ và cách chạy

Đặt đoạn mã sau cạnh `lesson.hpp` và biên dịch với C++17.

```cpp
#include "lesson.hpp"
#include <iostream>

int main() {
    lab::Solution solution;
    std::cout << std::boolalpha
              << solution.canMakeSubsequence("axc", "abc") << '\n'
              << solution.canMakeSubsequence("ba", "ab") << '\n';
}
```

Dòng đầu in `true` vì có thể đổi `x` thành `b`. Dòng sau in `false`
vì khi hai chuỗi dài bằng nhau, phải dùng toàn bộ `t` và hai ký tự
ở vị trí tương ứng đều khác nhau.

Từ thư mục gốc, chạy `make test`. Để chạy riêng với `NDEBUG`, dùng
các lệnh sau trong thư mục bài học.

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lesson-3983-test
/tmp/lesson-3983-test
```

## Kiểm thử

Các ca có đáp án xác định trực tiếp gồm chuỗi một ký tự, chuỗi đích
quá ngắn, ghép nguyên trạng, thay ở đầu, giữa hoặc cuối và những cặp
cần hai lần thay. Những ca dài 100.000 ký tự kiểm tra giới hạn độ dài.

Bộ kiểm thử còn đối chiếu mọi cặp chuỗi trên bảng chữ cái `{a, b}` có
độ dài từ 1 đến 5. Lời giải vét cạn liệt kê tập vị trí được chọn trong
`t`, giữ các dãy có cùng độ dài với `s` rồi đếm số ký tự khác nhau.
Khi kết quả sai, chương trình in thông tin đầu vào và thoát với mã
khác 0, kể cả khi định nghĩa `NDEBUG`.

## Bài tập

1. Mở rộng thuật toán cho tối đa hai lần thay. Giải thích thứ tự cập
   nhật các trạng thái để một ký tự trong `t` chỉ được dùng một lần.
2. Mở rộng giao diện để trả về một dãy chỉ số trong `t` chứng minh kết
   quả `true`. Thêm kiểm thử kiểm tra thứ tự và số vị trí khác nhau.
