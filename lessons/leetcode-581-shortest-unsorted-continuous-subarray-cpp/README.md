# LeetCode 581: Shortest Unsorted Continuous Subarray — Hai lượt quét tìm biên của đoạn cần sắp

Nguồn: [LeetCode 581: Shortest Unsorted Continuous Subarray](https://leetcode.com/problems/shortest-unsorted-continuous-subarray/), Medium.
Bài bổ sung ngày **2026-12-03**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::findUnsortedSubarray(std::vector<int>& nums)` trả độ dài
ngắn nhất của một đoạn liên tiếp mà khi sắp riêng đoạn đó theo thứ tự
không giảm, toàn mảng sẽ không giảm. Mảng đã có thứ tự trả 0; các giá trị
bằng nhau được phép đứng cạnh nhau. Hàm không thay đổi input.

Tiền điều kiện: `1 <= n <= 10000`, `-100000 <= nums[i] <= 100000`.
Không xác minh input ngoài miền, đặc biệt không nhận mảng rỗng.

## Tìm hai đầu của phần sai thứ tự

Quét trái sang phải, giữ giá trị lớn nhất đã gặp. Nếu giá trị hiện tại
nhỏ hơn maximum, có một giá trị lớn hơn ở phía trái: ghi nhận chỉ số
hiện tại làm biên phải mới. Nếu không gặp tình huống này, mảng đã không
giảm, trả 0. Dấu so sánh phải là `<`, không phải `<=`.

Quét phải sang trái, giữ giá trị nhỏ nhất đã gặp. Nếu giá trị hiện tại
lớn hơn minimum, ghi nhận nó làm biên trái mới. Trả `right - left + 1`.
Không cần sắp hoặc sao chép mảng trong lời giải.

## Chứng minh biên ngắn nhất

Một cặp nghịch thế là i < j nhưng nums[i] > nums[j]. Mọi đoạn sắp có
thể sửa cả mảng phải chứa **cả hai đầu** của mỗi cặp: nếu chỉ chứa một
đầu, vẫn còn một giá trị ở phía sai của đầu cố định bên ngoài đoạn.
Lượt quét đầu tìm j lớn nhất của mọi nghịch thế; lượt sau tìm i nhỏ
nhất. Vì vậy mọi lời giải phải chứa đoạn `[left,right]`.

Sắp đoạn này cũng đủ: không có nghịch thế nào có một đầu nằm ngoài
đoạn, và mọi cặp bên trong được sửa sau sắp. Do đó toàn mảng không giảm
và đoạn trả về đạt độ dài tối thiểu. Khi không có nghịch thế, kết quả 0
phù hợp mà không cần đoạn không rỗng.

## Độ phức tạp

Hai lượt quét dùng **O(n)** thời gian và **O(1)** bộ nhớ phụ. Chỉ số và
giá trị đều vừa `int`; không trừ hai giá trị input để so sánh.

## Ví dụ tự xây dựng

`{1,5,3,3,7}` cần sắp đoạn `{5,3,3}` dài 3. Lượt đầu dừng cập nhật biên
phải ở chỉ số 3; lượt sau tìm biên trái là 1. Hai số 3 bằng nhau không
làm phát sinh nghịch thế mới với nhau.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc581-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> values{1,5,3,3,7};
    std::cout << lab::Solution{}.findUnsortedSubarray(values) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc581-example.cpp -o /tmp/lc581-example
/tmp/lc581-example
```

Kết quả với implementation này:

```text
3
```

## Kiểm thử và trường hợp biên

Oracle thử mọi đoạn theo độ dài tăng dần, sắp bản sao rồi kiểm tra cả
mảng. Cách này độc lập với hai lượt cực trị. Vét cạn **3279** mảng trên
`{-1,0,1}` dài 1 tới 7, thêm 500 mảng seed cố định trong miền nguồn.
Mỗi ca xác nhận input giữ nguyên.

Biên gồm singleton, mảng đã sắp, giá trị lặp, số âm, hai cực trị của
miền và nhiều nghịch thế chồng nhau. Với n = 10000, kiểm tra mảng đã
sắp, đổi hai phần tử kề nhau, đảo đoạn `[1000,9000)` cần độ dài 8000 và
đảo toàn mảng cần độ dài 10000.

## Bài tập tự luyện

1. Viết lời giải bằng bản sao đã sắp rồi tìm hai vị trí khác đầu/cuối.
2. Dùng stack đơn điệu để tìm hai biên và so sánh bộ nhớ.
3. Trả cả hai chỉ số; quy ước kết quả khi mảng đã sắp như thế nào?

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc581-test
/tmp/lc581-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc581-ndebug
/tmp/lc581-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dựa vào `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
