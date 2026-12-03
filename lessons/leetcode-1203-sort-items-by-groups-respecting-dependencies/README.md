# LeetCode 1203: Sort Items by Groups Respecting Dependencies — Hai thứ tự topo và các khối liên tiếp

Nguồn: [LeetCode 1203: Sort Items by Groups Respecting Dependencies](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/), Hard.
Daily công khai ngày **2026-12-03**. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::sortItems(int n, int m, std::vector<int>& group,
std::vector<std::vector<int>>& beforeItems)` trả một hoán vị của `0..n-1`
sao cho mỗi nhóm có sẵn chiếm một đoạn liên tiếp và mọi phần tử trong
`beforeItems[i]` đứng trước i. Trả `{}` khi không có cách sắp. Có thể có
nhiều đáp án; không yêu cầu thứ tự từ điển. Hai input được giữ nguyên.

Tiền điều kiện: `1 <= m <= n <= 30000`; hai mảng có độ dài n;
`-1 <= group[i] < m`. Mỗi danh sách phụ thuộc chứa các ID hợp lệ, không
lặp và khác i. Nhóm có thể rỗng. Giá trị -1 nghĩa là **không có nhóm**,
không bắt các phần tử -1 phải đứng cạnh nhau. Không xác minh ngoài miền.

## Hai đồ thị

Sao chép group, cấp một ID nhóm mới **riêng biệt** cho mỗi phần tử -1.
Điều này chỉ tạo khối một phần tử nên không thêm ràng buộc. Với mỗi quan
hệ u phải đứng trước v, thêm cạnh u → v vào đồ thị phần tử. Nếu hai nhóm
khác nhau, thêm cạnh nhóm(u) → nhóm(v) vào đồ thị nhóm.

Dùng Kahn trên từng đồ thị: đưa mọi đỉnh có bậc vào 0 vào hàng đợi, lấy
ra và giảm bậc vào của các đỉnh kề. Giữ cả các nhóm gốc rỗng trong đồ thị.
Nhiều quan hệ phần tử có thể tạo cùng một cạnh nhóm: implementation giữ
mọi bản sao trong cả danh sách kề lẫn bậc vào, rồi giảm đủ số lần.

Nếu một thứ tự topo không chứa đủ đỉnh, trả rỗng. Nếu cả hai hợp lệ,
phân các phần tử theo nhóm, **giữ thứ tự topo phần tử trong mỗi nhóm**;
sau đó nối các khối theo thứ tự topo nhóm.

## Vì sao đúng?

Trong cùng nhóm, phép lọc giữ nguyên thứ tự phần tử nên mọi cạnh nội bộ
vẫn được tôn trọng. Với cạnh khác nhóm, thứ tự topo nhóm đặt toàn bộ
nhóm nguồn trước nhóm đích. Mỗi phần tử xuất hiện đúng một lần và mỗi
nhóm được xuất đúng một khối, nên kết quả thỏa cả hai điều kiện.

Ngược lại, chu trình phần tử khiến mọi thứ tự phụ thuộc bất khả thi.
Trong một kết quả hợp lệ, các nhóm là các khối không giao nhau: mỗi cạnh
khác nhóm buộc khối nguồn đứng trước khối đích. Vì thế chu trình nhóm
cũng khiến bài toán bất khả thi, ngay cả khi đồ thị phần tử không có
chu trình. Kahn phát hiện đúng hai lý do không thể có lời giải này.

## Độ phức tạp

Gọi E là tổng độ dài các danh sách phụ thuộc. Có tối đa `m + n` nhóm
sau khi cấp ID mới. Thời gian và bộ nhớ phụ đều **O(n + m + E)**, kể cả
các cạnh nhóm lặp. Không dùng đệ quy. Bậc vào nhóm tối đa E, mà
`E <= n(n-1) <= 899970000`, vừa `int` trong miền nguồn.

## Ví dụ tự xây dựng

Với nhóm `{0,1,0,1,-1,-1}`, các quan hệ `0 → 1`, `2 → 3`, `3 → 4`,
`4 → 5` cho một đáp án `0 2 1 3 4 5`. Hai nhóm đầu tạo hai khối;
phần tử 4 và 5 là hai khối độc lập. Nếu thêm cạnh `3 → 0`, hai nhóm
0 và 1 tạo chu trình, dù có thể chưa có chu trình phần tử.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc1203-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> group{0,1,0,1,-1,-1};
    std::vector<std::vector<int>> before{{},{0},{},{2},{3},{4}};
    const auto order = lab::Solution{}.sortItems(6,2,group,before);
    for (std::size_t i = 0; i < order.size(); ++i)
        std::cout << (i == 0 ? "" : " ") << order[i];
    std::cout << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc1203-example.cpp -o /tmp/lc1203-example
/tmp/lc1203-example
```

Kết quả với implementation này:

```text
0 2 1 3 4 5
```

## Kiểm thử và trường hợp biên

Validator kiểm tra hoán vị, vị trí của từng cạnh và độ dài khối của mỗi
nhóm gốc; không ép một đáp án cố định. Oracle độc lập thử mọi hoán vị
để xác định có tồn tại đáp án. Vét cạn **1766** cấu hình: n từ 1 tới 3,
m = min(n,2), mọi cách gán nhóm và mọi đồ thị có hướng không có self-loop.
Thêm 300 ca seed cố định với n tới 7 dùng cùng oracle vét cạn.

Các ca riêng tách chu trình nhóm khỏi chu trình nội bộ, nhóm rỗng,
cạnh nhóm lặp, các phần tử -1 xen giữa những nhóm khác và việc gọi lại
cùng một `Solution`. Chuỗi 30000 phần tử được thử khi mỗi phần tử có
nhóm riêng, khi tất cả cùng nhóm, và khi hai nhóm xen kẽ tạo chu trình.
Mọi ca kiểm tra hai input không bị đổi.

## Bài tập tự luyện

1. Chỉ lưu cạnh nội bộ trong đồ thị phần tử có còn đúng không? Chứng minh.
2. Khử trùng cạnh nhóm rồi cập nhật bậc vào tương ứng; so sánh bộ nhớ.
3. Trả một chu trình làm bằng chứng khi không có lời giải.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc1203-test
/tmp/lc1203-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc1203-ndebug
/tmp/lc1203-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dựa vào `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
