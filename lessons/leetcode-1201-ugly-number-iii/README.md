# LeetCode 1201: Ugly Number III — Đếm bằng bao hàm–loại trừ và tìm theo thứ hạng

Nguồn: [LeetCode 1201: Ugly Number III](https://leetcode.com/problems/ugly-number-iii/), Medium.
LeetCode Daily ngày **2026-12-01**. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::nthUglyNumber(int n, int a, int b, int c)` trả số nguyên
dương thứ n chia hết cho ít nhất một trong ba số a, b, c. Một số chia
hết cho nhiều số vẫn chỉ được đếm một lần. Đây là hợp các bội số, không
phải bài chỉ có thừa số nguyên tố2/3/5.

Tiền điều kiện: `1 <= n,a,b,c <= 1000000000`, `a*b*c <= 10^18`, đáp án
được bảo đảm thuộc `[1,2000000000]`. Không xác minh input ngoài miền.

## Đếm số phần tử không vượt x

Có `floor(x/a)` bội của a trong `[1,x]`, tương tự cho b và c. Cộng ba
lượng này sẽ đếm lặp phần giao. Dùng bao hàm–loại trừ:

`count(x) = x/a + x/b + x/c - x/lcm(a,b) - x/lcm(a,c) - x/lcm(b,c) + x/lcm(a,b,c)`.

Các phép chia là chia nguyên không âm. Một số thuộc đúng hai tập có
hệ số `2-1=1`; thuộc cả ba có hệ số `3-3+1=1`. Công thức vẫn đúng nếu
các divisor bằng nhau hoặc một divisor chia hết divisor khác.

## Tìm vị trí đầu tiên có đủ n phần tử

`count(x)` không giảm theo x. Tìm kiếm nhị phân trên đoạn đóng
`[1,2000000000]`: nếu `count(mid) >= n`, giữ mid và nửa trái; nếu ít hơn,
bỏ toàn bộ tới mid. Bất biến là đáp án nhỏ nhất thỏa điều kiện vẫn trong
đoạn. Mỗi vòng giảm đoạn; khi hai biên gặp nhau, đó là số thứ n.
Không trả ngay khi `count(mid)==n`, vì nhiều x liên tiếp có thể cùng số đếm.

## Số học và độ phức tạp

Tính các LCM bằng `std::lcm` trên `long long`, không nhân hai int trước
khi chuyển kiểu. Mỗi LCM không lớn hơn tích a*b*c, nên không vượt `1e18`
theo đúng tiền điều kiện và vừa 64-bit có dấu. Không suy rộng sang input
có tích lớn hơn chỉ vì từng divisor riêng lẻ vẫn nhỏ.

x và số đếm cũng dùng `long long`: khi a=b=c=1, tổng ba thương có thể
lên tới `6e9` trước khi trừ phần giao. Kết quả cuối `<=2e9` trả int an toàn.
Gọi `U=2e9`, `A=max(a,b,c)`: thời gian **O(log U + log A)** gồm số vòng
binary search và các GCD trong bốn LCM; bộ nhớ phụ **O(1)**.

## Ví dụ tự xây dựng

Với `a=4,b=6,c=9`, dãy đầu là `4,6,8,9,12,16,18,20`.
Số thứ8 là **20**. Giá trị12 đồng thời là bội4 và6 nhưng chỉ xuất hiện một lần.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc1201-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::cout << lab::Solution{}.nthUglyNumber(8,4,6,9) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc1201-example.cpp -o /tmp/lc1201-example
/tmp/lc1201-example
```

Kết quả:

```text
20
```

## Kiểm thử và trường hợp biên

Oracle quét lần lượt số nguyên dương và kiểm tra ba phép chia dư, không
dùng LCM, bao hàm–loại trừ hoặc binary search. Có **60000** ca: mọi bộ
`a,b,c=1..10`, mọi thứ hạng `1..60`. Bộ lớn còn tạo hợp các bội bằng
`std::set` để kiểm tra divisor gần một triệu có LCM gần `1e18`.

Các biên gồm divisor1, ba divisor bằng nhau, chia hết lẫn nhau, rank1e9,
đáp án2e9, tíchabc đúng1e18 và tổng trung gian6e9. Mọi input test đều tuân
thủ cả điều kiện tích lẫn bảo đảm đáp án; không dùng bộ1e9/1e9/1e9 vượt miền.

## Bài tập tự luyện

1. Giải thích vì sao tìm giá trị đầu tiên có count>=n tốt hơn dừng ở count=n.
2. Nếu bỏ giới hạn tíchabc, thiết kế LCM bão hòa theo U để tránh tràn số.
3. Mở rộng thành bốn divisor và viết các hệ số bao hàm–loại trừ.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc1201-test
/tmp/lc1201-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc1201-ndebug
/tmp/lc1201-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
