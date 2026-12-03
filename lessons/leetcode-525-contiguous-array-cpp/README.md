# LeetCode 525: Contiguous Array — Lưu lần đầu của mỗi cân bằng tiền tố

Nguồn: [LeetCode 525: Contiguous Array](https://leetcode.com/problems/contiguous-array/), Medium.
Bài bổ sung ngày **2026-12-03**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::findMaxLength(std::vector<int>& nums)` trả độ dài lớn
nhất của một đoạn liên tiếp có số lượng 0 bằng số lượng 1. Nếu không có
đoạn không rỗng thỏa điều kiện, trả 0. Input được giữ nguyên.

Tiền điều kiện: `1 <= n <= 100000`, mỗi phần tử bằng 0 hoặc 1.
Không xác minh dữ liệu ngoài miền.

## Từ đếm hai loại sang hiệu tiền tố

Cho 0 đóng góp -1, cho 1 đóng góp +1. Gọi balance là tổng của tiền tố
đã duyệt. Một đoạn cân bằng khi tổng đóng góp bằng 0, tương đương hai
cân bằng tiền tố ở trước và sau đoạn bằng nhau.

Khởi tạo cân bằng 0 tại chỉ số -1 để đếm được đoạn bắt đầu từ 0.
Với mỗi vị trí i, cập nhật balance. Nếu đây là lần đầu thấy nó, lưu i;
nếu đã có lần đầu tại j, lấy `i - j` để cập nhật độ dài lớn nhất.
**Không ghi đè lần đầu**, vì một j nhỏ hơn luôn tạo đoạn dài hơn cho
mọi điểm kết thúc sau này có cùng balance.

Balance nằm trong `[-n,n]`, nên dùng vector `earliest` dài `2n + 1` và
địa chỉ `balance + n`. Sentinel -2 phân biệt chưa gặp với chỉ số -1 hợp
lệ của tiền tố rỗng. Mảng trực tiếp cho thời gian mỗi thao tác O(1).

## Vì sao tìm được đoạn dài nhất?

Mọi độ dài được xét đều nối hai tiền tố bằng nhau nên có số 0 bằng số 1.
Với mỗi điểm kết thúc, mọi đoạn hợp lệ bắt đầu sau một tiền tố cùng
balance. Chọn lần đầu của balance này cho đoạn dài nhất kết thúc tại
đó. Lấy lớn nhất qua mọi điểm kết thúc vì thế cho tối ưu toàn cục.

## Độ phức tạp

Khởi tạo bảng và duyệt mảng dùng **O(n)** thời gian, **O(n)** bộ nhớ phụ.
Balance là số có dấu; các giá trị từ -100000 tới 100000, chỉ số bảng và
độ dài không quá 200000 đều vừa `int`.

## Ví dụ tự xây dựng

`{1,1,0,0,1,0,1}` có các balance sau phần tử lần lượt là
`1,2,1,0,1,0,1`. Balance 0 xuất hiện từ vị trí -1, lại gặp ở chỉ số 5,
cho đoạn dài 6. Mảng dài lẻ 7 không thể cân bằng toàn bộ, nên 6 là tối đa.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc525-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> values{1,1,0,0,1,0,1};
    std::cout << lab::Solution{}.findMaxLength(values) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc525-example.cpp -o /tmp/lc525-example
/tmp/lc525-example
```

Kết quả với implementation này:

```text
6
```

## Kiểm thử và trường hợp biên

Oracle đếm riêng số 0 và 1 cho mọi đoạn, không dùng tổng tiền tố.
Vét cạn **8190** mảng nhị phân dài 1 tới 12, kiểm tra cả kết quả lẫn
việc giữ nguyên input. Singleton và mảng toàn một giá trị phải trả 0.

Với n = 100000, kiểm tra toàn 0, toàn 1, xen kẽ, và khối 50000 số 0
nối 50000 số 1. Mảng xen kẽ dài 99999 cho 99998. Các ca này bảo vệ
cân bằng âm/dương, đoạn bắt đầu từ đầu mảng, việc giữ lần đầu và giới
hạn bảng. Test vẫn hoạt động khi bật `NDEBUG`.

## Bài tập tự luyện

1. Đếm tổng số đoạn cân bằng bằng tần suất mỗi balance.
2. Trả cả chỉ số đầu/cuối, ưu tiên đoạn bắt đầu sớm khi bằng độ dài.
3. Tổng quát hóa cho ba loại phần tử có số lượng bằng nhau.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc525-test
/tmp/lc525-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc525-ndebug
/tmp/lc525-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dựa vào `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
