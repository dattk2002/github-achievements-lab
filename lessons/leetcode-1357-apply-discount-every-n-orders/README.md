# LeetCode 1357: Apply Discount Every n Orders — Bảng giá theo ID và chu kỳ hóa đơn

Nguồn: [LeetCode 1357: Apply Discount Every n Orders](https://leetcode.com/problems/apply-discount-every-n-orders/), Medium.
LeetCode Daily ngày **2026-11-30**. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Cashier(int n, int discount, std::vector<int>& products, std::vector<int>& prices)`
khởi tạo bảng giá sở hữu riêng. `getBill(std::vector<int> product, std::vector<int> amount)`
trả `double`: cộng giá nhân số lượng rồi giảm `discount` phần trăm cho
mỗi khách thứ `n,2n,3n,...`. Mỗi lần gọi là một khách, không phụ thuộc số
mặt hàng. Không làm tròn thành số nguyên, không thay đổi các vector của caller.

Tiền điều kiện: `1 <= n <= 10000`, `0 <= discount <= 100`; danh mục có
`1..200` ID phân biệt trong `[1,200]`, giá trong `[1,1000]`. Hai vector
song song luôn cùng độ dài. Hóa đơn không rỗng, ID không trùng và có trong
danh mục, số lượng trong `[1,1000]`. Tối đa 1000 lần gọi mỗi đối tượng.
Không xác minh dữ liệu ngoài miền; kết quả được so với sai số tuyệt đối `1e-5`.

## Thiết kế trạng thái

ID nhỏ và bị chặn nên dùng `std::array<int,201>`: `price_[id]` là giá của
ID, không phải giá tại vị trí ID trong vector nguồn. Constructor chép
các cặp ID/giá vào bảng; thay vector nguồn sau đó không đổi bảng giá đã tạo.

`customers_` đếm số khách kể từ lần giảm giá gần nhất, khởi tạo bằng 0.
Mỗi hóa đơn tăng đúng một lần. Nếu đạt `period_`, áp dụng giảm giá rồi đặt
lại 0. Trạng thái nằm trong từng `Cashier`, nên hai quầy độc lập có thể
được gọi xen kẽ. Ngay cả mức giảm 0% hoặc 100% vẫn phải cập nhật chu kỳ.

## Tính đúng đắn và số học

Sau `t` hóa đơn, `customers_ = t mod n`. Bất biến đúng lúc khởi tạo;
tăng một và đặt về 0 tại `n` bảo toàn nó. Nhánh giảm giá vì vậy được chọn
chính xác khi số lần gọi chia hết cho `n`.

Mỗi dòng hóa đơn lấy đúng giá theo ID và đóng góp `price * amount`.
Tổng lớn nhất là `200 * 1000 * 1000 = 200000000`. Tuy tổng còn vừa `int`,
nhân tiếp với `100-discount` có thể tới 20 tỷ. Lời giải dùng `long long`
cho tổng và tử số, sau đó chia cho **`100.0`** để giữ phần thập phân.
Không dùng phép chia nguyên `(100-discount)/100` trước khi nhân.

## Độ phức tạp

Với `P` sản phẩm và `M` dòng hóa đơn, constructor tốn **O(P+201)**, mỗi
hóa đơn **O(M)**. Đối tượng chiếm **O(201)** bộ nhớ, hằng số theo miền ID.
Vòng tính tổng dùng O(1) biến phụ. Chữ ký nguồn truyền hai vector hóa đơn
bằng giá trị, nên khi caller đưa lvalue có thêm **O(M)** bộ nhớ cho bản sao;
không giấu chi phí này trong tuyên bố O(1).

## Ví dụ tự xây dựng

Danh mục ID `{8,2,19}`, giá `{125,40,215}`, giảm 15% mỗi hai khách.
Hóa đơn đầu mua hai bản ID19 và ba bản ID2: tổng `550`, chưa giảm.
Hóa đơn thứ hai mua ba bản ID8: `375 * 85/100 = 318.75`.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc1357-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> ids{8,2,19}, prices{125,40,215};
    lab::Cashier cashier(2,15,ids,prices);
    std::cout << cashier.getBill({19,2},{2,3}) << '\n';
    std::cout << cashier.getBill({8},{3}) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc1357-example.cpp -o /tmp/lc1357-example
/tmp/lc1357-example
```

Kết quả:

```text
550
318.75
```

## Kiểm thử và trường hợp biên

Oracle độc lập tìm ID bằng quét tuyến tính danh mục, đếm tổng lượt gọi ở
bên ngoài rồi tính phân số bằng số nguyên và `long double`. Có **29997**
hóa đơn cho mọi chu kỳ `1..9`, mọi mức giảm `0..100`, 33 lượt mỗi cấu hình,
với số dòng và thứ tự ID thay đổi. Kết quả phải hữu hạn và sai số không quá `1e-5`.

Các ca riêng kiểm tra tiền lẻ `318.75`, `668660.67`, chu kỳ lặp, danh mục
bất biến và do đối tượng sở hữu, ID200, tổng 200 triệu, giảm 100%, chu kỳ
10000 chưa đạt trong 1000 khách, hai quầy xen kẽ và input không đổi.
Các ca này bắt lỗi đếm mặt hàng thay khách, dùng vị trí làm ID, chia nguyên,
tràn tử số 32-bit hoặc dùng counter chung giữa các đối tượng.

## Bài tập tự luyện

1. Đổi bảng ID cố định sang `unordered_map` khi miền ID không còn nhỏ;
   phân biệt cận kỳ vọng với cận xấu nhất.
2. Nếu được đổi chữ ký, dùng tham chiếu const cho hóa đơn để bỏ bản sao.
3. Thêm cập nhật giá và mô tả rõ hóa đơn đang tính dùng phiên bản giá nào.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc1357-test
/tmp/lc1357-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc1357-ndebug
/tmp/lc1357-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
