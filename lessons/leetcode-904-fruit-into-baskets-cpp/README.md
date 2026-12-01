# LeetCode 904: Fruit Into Baskets — Cửa sổ liên tiếp có tối đa hai loại

Nguồn: [LeetCode 904: Fruit Into Baskets](https://leetcode.com/problems/fruit-into-baskets/), Medium.
Bài bổ sung ngày **2026-12-01**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::totalFruit(std::vector<int>& fruits)` trả độ dài đoạn
**liên tiếp** dài nhất chứa tối đa hai giá trị khác nhau. Mỗi cây đóng góp
một quả và không được bỏ qua cây ở giữa; không chỉ cộng tần suất hai loại
phổ biến nhất trên toàn mảng. Hàm giữ nguyên input.

Tiền điều kiện: `1 <= n <= 100000`, `0 <= fruits[i] < n`.
Một loại cũng hợp lệ, không bắt buộc dùng đủ hai giỏ. Không xác minh miền
đầu vào ngoài hợp đồng.

## Duy trì cửa sổ hợp lệ

Giữ đoạn đóng `[left,right]` và bảng đếm từng loại. Thêm quả tại right.
Nếu có hơn hai loại, giảm đếm quả tại left rồi tăng left; xóa khóa khỏi
bảng ngay khi tần suất về0. Lặp tới khi còn tối đa hai khóa, sau đó cập
nhật độ dài tốt nhất. Phải dùng `while`, vì một loại có thể xuất hiện
nhiều lần ở đầu cửa sổ trước khi thật sự biến mất.

Bảng là `std::map<int,int>`. Trước khi thêm có tối đa hai khóa, sau khi
thêm có tối đa ba; trong khi thu hẹp không phát sinh khóa mới.

## Bất biến và tính đúng đắn

Tần suất trong bảng luôn đúng cho cửa sổ hiện tại; xóa khóa0 khiến số
khóa đúng bằng số loại có mặt. Sau vòng thu hẹp, cửa sổ hợp lệ.

Khi left bị tăng vì có ba loại, mọi cửa sổ dài hơn kết thúc tại right
và bắt đầu trước left cũng chứa ba loại, nên không hợp lệ. Những điểm
bắt đầu đã bị bỏ ở lượt trước không thể trở nên hợp lệ khi thêm cây mới.
Do đó mỗi right được xét với cửa sổ hợp lệ dài nhất cần quan tâm; lấy
max qua mọi right cho đáp án toàn cục.

## Độ phức tạp

Mỗi phần tử được thêm một lần, bỏ nhiều nhất một lần. Map chứa tối đa
ba khóa nên mỗi thao tác O(log3)=O(1), cho **O(n)** thời gian xấu nhất và
**O(1)** bộ nhớ phụ. Không cấp phát mảng tần suất kích thước n và không
lưu mọi loại của toàn bộ input.

## Ví dụ tự xây dựng

`{0,1,1,2,1,2,3}` có đoạn `{1,1,2,1,2}` dài **5**.
Loại0 ở đầu và loại3 ở cuối khiến cả mảng không thể dùng chung hai giỏ.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc904-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> fruits{0,1,1,2,1,2,3};
    std::cout << lab::Solution{}.totalFruit(fruits) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc904-example.cpp -o /tmp/lc904-example
/tmp/lc904-example
```

Kết quả:

```text
5
```

## Kiểm thử và trường hợp biên

Oracle duyệt mọi đoạn và dùng set đếm loại, không dùng cửa sổ hai con trỏ.
Có **29516** mảng độ dài1..9 trên miền `0..min(2,n-1)`, bảo đảm mọi ID
đều nhỏ hơn n ngay cả với mảng rất ngắn. Thêm1000 mảng seed cố định.

Các biên100000 phần tử gồm một loại, hai loại xen kẽ với ID99999,
chu kỳ ba loại, ba khối dài và toàn giá trị khác nhau. Các ca này bắt
không xóa khóa0, chỉ thu hẹp một lần, đếm toàn mảng thay đoạn liên tiếp,
đặt lại cửa sổ quá nhiều và vô tình sửa input.

## Bài tập tự luyện

1. Tổng quát thành tối đa k loại và nêu lại thời gian/bộ nhớ khi k thay đổi.
2. Viết phiên bản O(1) chỉ lưu hai loại và độ dài nhóm cuối cùng.
3. Trả thêm hai chỉ số của một đoạn tối ưu và chọn quy tắc xử lý hòa.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc904-test
/tmp/lc904-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc904-ndebug
/tmp/lc904-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
