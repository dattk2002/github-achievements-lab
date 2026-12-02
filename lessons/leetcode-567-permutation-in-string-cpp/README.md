# LeetCode 567: Permutation in String — Cửa sổ cố định và tần suất ký tự

Nguồn: [LeetCode 567: Permutation in String](https://leetcode.com/problems/permutation-in-string/), Medium.
Bài bổ sung ngày **2026-12-02**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::checkInclusion(std::string s1, std::string s2)` trả true
nếu có một đoạn con liên tiếp của s2 là hoán vị của s1. Phải giữ đúng
số lần xuất hiện mỗi ký tự; chỉ giống tập ký tự là chưa đủ. Không cần
liệt kê các hoán vị. Hai chuỗi của caller không bị sửa vì truyền bằng giá trị.

Tiền điều kiện: mỗi chuỗi dài 1..10000, chỉ chứa chữ thường a..z.
Không xác minh dữ liệu ngoài miền. Nếu s1 dài hơn s2, trả false ngay.

## Cửa sổ dài đúng m

Gọi m là độ dài s1. Lưu target bằng 26 tần suất, rồi duyệt s2 từ trái
sang phải với bảng window. Thêm ký tự tại right. Nếu đã đi qua m vị trí,
trừ ký tự tại `right-m` để giữ cửa sổ dài không quá m. Chỉ so hai bảng
khi đã có đủ m ký tự, tức `right+1 >= m`.

Phải loại ký tự cũ trước khi so sánh. Các cửa sổ đầu chưa đủ m không
phải ứng viên. So sánh cả 26 tần suất bảo vệ trường hợp mẫu `"aab"` nhưng
đoạn đang xét là `"abb"`: cùng hai loại ký tự nhưng không là hoán vị.

## Tính đúng đắn

Sau khi cập nhật và loại ký tự cũ, window đếm đúng đoạn dài min(m,right+1)
kết thúc tại right. Hai chuỗi cùng độ dài là hoán vị của nhau khi và chỉ
khi mọi tần suất ký tự bằng nhau. Thuật toán xét từng đoạn dài m của s2
đúng một lần; vì thế trả true đúng khi tồn tại hoán vị liên tiếp.

## Độ phức tạp

Điền target tốn O(m), duyệt s2 tốn O(26*n), tương đương **O(m+n)** vì
bảng chữ cái cố định. Hai bảng đếm dùng **O(1)** bộ nhớ phụ cho thuật toán.
Chữ ký nguồn truyền hai string bằng giá trị, nên bản sao khi caller
truyền lvalue có thêm **O(m+n)** bộ nhớ; không bỏ qua chi phí giao diện này.

## Ví dụ tự xây dựng

Mẫu `"cab"` xuất hiện dưới dạng `"acb"` trong `"xxacbyy"`, nên trả true.
Với `"xxaccbyy"`, không cửa sổ dài 3 nào có đúng một a, một b, một c,
nên trả false dù cả ba ký tự đều có trong toàn chuỗi.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc567-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::cout << std::boolalpha << lab::Solution{}.checkInclusion("cab","xxacbyy") << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc567-example.cpp -o /tmp/lc567-example
/tmp/lc567-example
```

Kết quả:

```text
true
```

## Kiểm thử và trường hợp biên

Oracle sắp mẫu và từng substring cùng độ dài, không dùng bảng tần suất
hoặc cửa sổ cập nhật tăng/giảm. Có **131040** cặp: mọi mẫu a/b/c dài 1..4,
mọi văn bản a/b/c dài 1..6. Thêm 500 ca seed cố định trên đủ 26 chữ, một nửa
được chèn hoán vị để bảo đảm có nhiều ca true.

Các ca riêng kiểm tra ký tự lặp, m>n, cửa sổ cuối văn bản và hai chuỗi
độ dài 10000 giống hoặc khác đúng một chữ. Chúng bắt so theo set, quên
trừ ký tự cũ, so quá sớm và bỏ sót cửa sổ cuối.

## Bài tập tự luyện

1. Dùng một bảng chênh lệch và số ô khác 0 để tránh so 26 ô mỗi lượt.
2. Trả mọi chỉ số bắt đầu của các hoán vị thay vì chỉ bool.
3. Nếu alphabet là Unicode, cần đổi giả thiết chỉ số ký tự và bộ nhớ như thế nào?

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc567-test
/tmp/lc567-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc567-ndebug
/tmp/lc567-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
