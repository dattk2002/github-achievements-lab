# LeetCode 84: Largest Rectangle in Histogram — Stack đơn điệu và biên hình chữ nhật

Nguồn: [LeetCode 84: Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/), Hard.
Bài bổ sung ngày **2026-11-30**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::largestRectangleArea(std::vector<int>& heights)` trả diện
tích hình chữ nhật lớn nhất nằm dưới histogram. Mỗi cột rộng 1; hình chữ
nhật chọn một đoạn cột liên tiếp và chiều cao không vượt cột thấp nhất.
Hàm giữ nguyên input. Tiền điều kiện: `1 <= n <= 100000`,
`0 <= heights[i] <= 10000`; không xác minh đầu vào ngoài miền này.

## Chốt diện tích khi gặp cột thấp hơn

Duyệt từ trái sang phải, giữ stack chỉ số có chiều cao **không giảm**.
Khi cột hiện tại thấp hơn đỉnh stack, lấy đỉnh ra. Gọi chiều cao vừa lấy
là `h`, vị trí hiện tại là `i`. Biên phải của ứng viên là `i-1`. Sau khi
pop, biên trái là `stack.back()+1`, hoặc 0 nếu stack rỗng. Diện tích là
`h * (i-left)`; không phải `h * (i-popped_index)`.

Duyệt thêm một cột ảo cao 0 tại `i=n` để chốt mọi cột dương còn chờ.
Không thêm số 0 vào vector gốc, cũng không đưa chỉ số ảo vào stack.
Những cột cao 0 có thể còn lại nhưng chỉ cho diện tích 0 đã được xét.

## Bất biến và tính đầy đủ

Chỉ số trên stack tăng và chiều cao không giảm; mỗi chỉ số đang chờ một
cột thấp hơn bên phải để chốt ứng viên. Khi một chỉ số bị pop, mọi cột
trong đoạn tính diện tích đều cao ít nhất `h`, nên ứng viên hợp lệ.

Lời giải giữ các cột bằng nhau trong stack. Một bản ở phía phải có thể
chỉ tính được đoạn hẹp do bản bằng nó ở phía trái còn trong stack. Khi
bản trái nhất của mức cao đó bị pop, nó mở rộng qua cả nhóm và tính đủ
bề rộng. Vì vậy không được khẳng định biên trái sau mọi lần pop luôn có
chiều cao nhỏ hơn nghiêm ngặt.

Xét một hình chữ nhật tối ưu và mức cao nhỏ nhất trong đoạn của nó. Khi
cột trái nhất đạt mức đó được chốt tại cột thấp hơn đầu tiên bên phải
(hoặc cột ảo), ứng viên bao phủ ít nhất đoạn đang xét. Do không ứng viên
nào vượt khỏi histogram, giá trị lớn nhất tìm được chính là đáp án.

## Độ phức tạp

Mỗi chỉ số được push một lần, pop nhiều nhất một lần: tổng thời gian
**O(n)** dù có vòng `while` bên trong. Stack chiếm **O(n)** bộ nhớ phụ.
Tích được tính bằng `long long`; theo miền nguồn, kết quả không quá
`100000 * 10000 = 1000000000`, nên trả `int` an toàn.

## Ví dụ tự xây dựng

Với `[2,4,4,1,3]`, hai cột cao 4 cạnh nhau tạo diện tích `4*2 = 8`.
Nếu chỉ dùng vị trí cột vừa pop làm biên trái, rất dễ bỏ lỡ bề rộng 2.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc84-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> heights{2,4,4,1,3};
    std::cout << lab::Solution{}.largestRectangleArea(heights) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc84-example.cpp -o /tmp/lc84-example
/tmp/lc84-example
```

Kết quả:

```text
8
```

## Kiểm thử và trường hợp biên

Oracle duyệt mọi đoạn `[left,right]`, cập nhật min của đoạn rồi tính diện
tích, hoàn toàn không dùng stack. Có **97655** histogram độ dài `1..7`
với chiều cao `0..4`, cộng 500 mảng seed cố định so với oracle. Mọi ca
xác minh input không bị đổi, bao gồm không bị thêm cột sentinel.

Biên lớn có 100000 cột cao10000 cho diện tích `1e9`, toàn0, một thung lũng
0 chia đôi plateau. Dãy tăng và giảm độ dài10000 có đáp án `25005000`:
max của `h*(10001-h)`. Các ca này bắt lỗi không flush, lệch một biên,
xử lý cột bằng nhau và vòng lặp theo số cặp cột thay vì tuyến tính.

## Bài tập tự luyện

1. Đổi điều kiện pop thành `>=`; điều chỉnh và chứng minh bất biến mới.
2. Trả thêm hai biên và chiều cao của một hình chữ nhật tối ưu.
3. Dùng bài này theo từng hàng để giải hình chữ nhật toàn1 lớn nhất trong ma trận.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc84-test
/tmp/lc84-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc84-ndebug
/tmp/lc84-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
