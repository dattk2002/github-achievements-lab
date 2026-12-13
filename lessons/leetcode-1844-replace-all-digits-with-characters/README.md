# LeetCode 1844 — Thay chữ số bằng chữ cái

Ngày nguồn (`source_date`) **2026-12-13**. Độ khó **Easy**.
[Đề bài gốc trên LeetCode](https://leetcode.com/problems/replace-all-digits-with-characters/)

## Hợp đồng

`std::string lab::Solution::replaceDigits(std::string s)` giữ nguyên các
chữ cái ở chỉ số chẵn. Ở mỗi chỉ số lẻ, giá trị của chữ số cho biết
cần tiến bao nhiêu vị trí trong bảng chữ cái, bắt đầu từ chữ cái ngay
bên trái. Hàm trả về chuỗi đã thay thế với độ dài ban đầu.

Tiền điều kiện gồm `1 <= s.size() <= 100`, chỉ số chẵn chứa chữ thường
tiếng Anh và chỉ số lẻ chứa chữ số từ `0` đến `9`. Mỗi bước dịch phải
nằm trong phạm vi từ `a` đến `z`. Chỉ số được tính từ 0.

## Thuật toán và tính đúng đắn

Duyệt các chỉ số `1, 3, 5, ...` còn nằm trong chuỗi. Tìm vị trí của
`s[i - 1]` trong bảng chữ cái, đổi `s[i]` thành số bằng `s[i] - '0'`,
rồi cộng số đó vào vị trí vừa tìm để tra chữ cái thay thế.

Trước mỗi lượt, chữ cái ở `i - 1` vẫn là chữ cái gốc vì vòng lặp chỉ
ghi vào chỉ số lẻ. Chữ số ở `i` cũng còn nguyên vì các lượt trước chỉ
ghi vào những chỉ số nhỏ hơn. Do đó mỗi lượt dùng đúng cặp đầu vào.
Vòng lặp xử lý mọi chỉ số lẻ đúng một lần và giữ nguyên cả chữ cái
cuối nếu độ dài chuỗi là số lẻ.

Với `n = s.size()`, thời gian là **O(n)** vì mỗi lần tra bảng xét tối đa
26 chữ cái. Bộ nhớ phụ của vòng lặp là **O(1)**. Hàm sửa trực tiếp chuỗi
tham số theo giá trị. Khi truyền một biến chuỗi thông thường, bản sao
đối số cần **O(n)** thời gian và bộ nhớ.

## Ví dụ và cách chạy

Đặt chương trình sau cạnh `lesson.hpp` và biên dịch với C++17.

```cpp
#include "lesson.hpp"
#include <iostream>

int main() {
    lab::Solution solution;
    std::cout << solution.replaceDigits("m3q0y1") << '\n';
    std::cout << solution.replaceDigits("k9w") << '\n';
}
```

Dòng đầu in `mpqqyz` vì `m` tiến ba bước đến `p`, `q` giữ nguyên sau
không bước và `y` tiến một bước đến `z`. Dòng sau in `ktw` vì `k` tiến
chín bước đến `t`, còn `w` ở chỉ số chẵn.

Chạy toàn bộ kiểm thử bằng `make test` từ thư mục gốc. Để chạy riêng
bài này, dùng các lệnh sau trong thư mục bài học.

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lesson-1844-test
/tmp/lesson-1844-test
```

## Kiểm thử

Năm ca kiểm thử dùng kết quả tính tay. Chuỗi `r` có độ dài tối thiểu.
Chuỗi `z0` kiểm tra bước dịch bằng 0 ngay tại cuối bảng chữ cái.
Chuỗi `k9w` kiểm tra bước dịch lớn nhất và chữ cái cuối đứng riêng.
Chuỗi `m3q0y1` kiểm tra các bước dịch khác nhau trên nhiều cặp. Ca
dài 100 ký tự ghép 50 cặp `q9` và mong đợi 50 cặp `qz`, bao gồm
phép thay thế ở chỉ số 99. Khi kết quả sai, chương trình in đầu vào,
kết quả mong đợi và kết quả thực tế rồi thoát với mã khác 0, kể cả khi
định nghĩa `NDEBUG`.

## Bài tập

1. Tính tay kết quả của `b4x2m0` rồi thêm một ca kiểm thử cho chuỗi này.
2. Với một phiên bản cho phép dịch qua `z` và quay về `a`, hãy sửa công
   thức tra bảng và thêm ca kiểm thử trong đó `y3` cho kết quả `yb`.
