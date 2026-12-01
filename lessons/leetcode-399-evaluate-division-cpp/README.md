# LeetCode 399: Evaluate Division — Đồ thị tỉ số và BFS trong miền log

Nguồn: [LeetCode 399: Evaluate Division](https://leetcode.com/problems/evaluate-division/), Medium.
Bài bổ sung ngày **2026-12-01**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::calcEquation(std::vector<std::vector<std::string>>& equations, std::vector<double>& values, std::vector<std::vector<std::string>>& queries)`
trả tỉ số cho mỗi truy vấn theo đúng thứ tự, hoặc -1.0 nếu không suy ra
được. Biến chưa từng có trong equations là chưa xác định: `x/x` vẫn là -1
nếu x chưa biết. Biến đã biết chia cho chính nó có kết quả1. Inputs không bị thay đổi.

Tiền điều kiện: có1..20 phương trình và1..20 truy vấn; mỗi cặp có hai tên
biến dài1..5, chỉ chứa chữ thường và chữ số. Values dương, không quá20,
cùng độ dài equations; hệ không mâu thuẫn và không có chia cho0. Không
xác minh input ngoài miền. Kết quả dùng double, chịu sai số dấu phẩy động.

## Biểu diễn phương trình bằng cạnh

Nếu `a/b=v`, thêm cạnh `a->b` mang `log(v)` và `b->a` mang `-log(v)`.
Không tạo `1/v` trực tiếp. Với đường `a->b->c`, tỉ số là tích các cạnh
theo cách biểu diễn thường; trong miền log, tích trở thành tổng.
Bảng kề được dựng mới ở mỗi lần gọi, nên không lưu biến từ lần gọi trước.

Mỗi query kiểm tra cả hai tên có trong đồ thị trước. Nếu có, BFS từ tên
đầu, lưu cùng mỗi đỉnh tổng log tỉ số từ nguồn tới nó. Đánh dấu visited
ngay khi đưa vào queue để không lặp qua chu trình. Gặp đích thì gọi exp
một lần để đổi về tỉ số; hết queue mà chưa gặp thì trả -1.

## Tính đúng đắn và ổn định số học

Bất biến của mỗi trạng thái queue: tổng đang giữ là log của tỉ số nguồn
chia biến hiện tại theo một đường đã biết. Nối cạnh cộng đúng log của
bước tiếp theo; các biến trung gian triệt tiêu như khi nhân phân số.
Hệ không mâu thuẫn nên mọi đường giữa hai biến cho cùng tỉ số toán học.
BFS chỉ cần tìm đường, không tối ưu tổng log; cạnh log âm không gây vấn đề.

Visited không làm mất khả năng tìm đích vì một lần tới mỗi đỉnh đủ để
duyệt toàn bộ thành phần liên thông. Nguồn bằng đích đã biết có tổng0,
nên exp(0)=1. Nguồn chưa biết phải được loại trước bước này.

Log và tổng dùng long double. Ví dụ chuỗi có tỉ số các bước
`1e-200,1e-200,1e200,1e200` có đáp án1 nhưng nhân double sẽ về0 ở giữa.
Cộng log tránh mất thông tin đó và tránh tạo nghịch đảo cực lớn sớm.
Chỉ đổi về double ở đích; kết quả cuối vẫn theo khả năng biểu diễn của
giao diện double, không phải số học thực chính xác tùy ý.

## Độ phức tạp

Gọi V là số biến, E là số phương trình, Q là số truy vấn. Với hash table
và tên biến dài bị chặn, thời gian kỳ vọng **O(E+Q*(V+E))**. Bộ nhớ phụ
**O(V+E)** cho đồ thị, queue và visited, cộng **O(Q)** cho output.
Mỗi phương trình tạo hai cạnh, không dùng BFS để tìm đường ngắn nhất theo trọng số.

## Ví dụ tự xây dựng

Từ `ink/pen=2.5`, `pen/box=4`, suy ra **ink/box=10** và **box/ink=0.1**.
Một nhóm riêng `red/blue=0.2` không cho biết ink/red. Tên zz chưa có trong
hệ nên zz/zz không được tự gán1.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc399-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<std::vector<std::string>> equations{{"ink","pen"},{"pen","box"}};
    std::vector<double> values{2.5,4};
    std::vector<std::vector<std::string>> queries{{"ink","box"},{"box","ink"},{"zz","zz"}};
    for (double ratio : lab::Solution{}.calcEquation(equations,values,queries))
        std::cout << ratio << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc399-example.cpp -o /tmp/lc399-example
/tmp/lc399-example
```

Kết quả:

```text
10
0.1
-1
```

## Kiểm thử và trường hợp biên

Oracle gán thế ẩn cho bốn biến rồi lấy trực tiếp tỉ số hai thế; kết nối
được xác định bằng bao đóng bắc cầu bool, không dùng BFS có trọng số.
Mọi63 đồ thị vô hướng khác rỗng được kết hợp với256 phép gán thế lũy thừa2,
tạo **16128** hệ nhất quán, mỗi hệ20 query. Những biến không xuất hiện
trong cạnh vẫn được xét là chưa xác định, dù oracle có thế ẩn cho chúng.

Ca literal kiểm tra tỉ số thập phân, nghịch đảo, hai thành phần rời,
known-self và unknown-self. Có chuỗi20 cạnh và chuỗi rất nhỏ có tích
trung gian1e-400 nhưng kết quả cuối1. Test kiểm tra kết quả hữu hạn cho
các ca này, sai số không quá `1e-9*max(1,abs(expected))`, và inputs bất biến.
Cùng một Solution chạy mọi hệ để bắt state cũ bị giữ lại.

## Bài tập tự luyện

1. Thay BFS bằng DFS và giữ nguyên ý nghĩa trạng thái log tỉ số.
2. Thiết kế weighted union-find khi số query lớn hơn nhiều số phương trình.
3. Nếu nguồn cho phép mâu thuẫn, làm thế nào phát hiện chu trình có tổng log khác0?

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc399-test
/tmp/lc399-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc399-ndebug
/tmp/lc399-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
