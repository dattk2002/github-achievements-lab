# LeetCode 1202: Smallest String With Swaps — DSU và hoán vị trong thành phần liên thông

Nguồn: [LeetCode 1202: Smallest String With Swaps](https://leetcode.com/problems/smallest-string-with-swaps/), Medium.
LeetCode Daily ngày **2026-12-02**. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::smallestStringWithSwaps(std::string s, std::vector<std::vector<int>>& pairs)`
trả chuỗi nhỏ nhất theo thứ tự từ điển đạt được khi dùng các cặp hoán đổi
bao nhiêu lần tùy ý. Chỉ số bắt đầu từ 0. Hàm làm việc trên bản sao s và
không sửa pairs.

Tiền điều kiện: `1 <= s.size() <= 100000`, s chỉ gồm chữ thường tiếng Anh;
có 0..100000 cặp, mỗi cặp gồm hai chỉ số hợp lệ. Có thể có cặp tự nối hoặc
lặp lại. Không xác minh input ngoài miền nguồn.

## Từ cặp hoán đổi tới thành phần

Xem mỗi vị trí là một đỉnh, mỗi cặp là một cạnh vô hướng. Ký tự không
thể rời thành phần liên thông của vị trí ban đầu. Ngược lại, các phép
đổi trên cạnh của một đường đi cho phép đổi hai đầu đường; đi tiếp các
cạnh theo chiều ngược để khôi phục các vị trí giữa. Vì vậy mọi hoán vị
các vị trí trong một thành phần đều có thể thực hiện.

Dùng DSU để gom thành phần. `find` đi lặp và nén đường bằng path halving;
union gắn cây nhỏ vào cây lớn. Cặp tự nối hoặc hai đỉnh đã cùng gốc không
cần hợp nhất nữa. Không dùng DFS đệ quy trên đồ thị dài 100000 đỉnh.

## Tạo chuỗi nhỏ nhất

Sau khi union xong, gom ký tự vào nhóm theo gốc DSU. Sắp ký tự mỗi nhóm
theo thứ tự giảm, rồi duyệt vị trí từ trái sang phải: lấy ký tự nhỏ nhất
còn lại của đúng nhóm đó bằng `back()` và `pop_back()`.

Ở vị trí đầu tiên có thể khác một lời giải khác, chọn ký tự nhỏ nhất có
sẵn trong thành phần là lựa chọn tốt nhất. Mọi hoán vị trong thành phần
đều thực hiện được, nên lựa chọn này không phá khả năng điền phần sau.
Các thành phần độc lập, cho phép áp dụng lập luận lần lượt cho mọi vị trí.
Không được sắp toàn chuỗi nếu có nhiều thành phần tách rời.

## Độ phức tạp

Với n ký tự và P cặp, DSU tốn **O((n+P)*alpha(n))** khấu hao. Tổng sắp
các nhóm không vượt **O(n log n)**. Bộ nhớ phụ **O(n)** cho parent, size,
các nhóm và ký tự; không cần dựng bảng kề O(P). Bản sao input s cũng O(n).

## Ví dụ tự xây dựng

`s="zebra"`, pairs `{{0,2},{2,4},{1,3}}` tạo nhóm vị trí `{0,2,4}` có
ký tự z,b,a và nhóm `{1,3}` có e,r. Điền ký tự tăng theo vị trí cho kết
quả **`"aebrz"`**. Chuỗi toàn cục `"aberz"` nhỏ hơn nhưng không đạt được
vì b không được chuyển sang vị trí 1 thuộc nhóm khác.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc1202-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<std::vector<int>> pairs{{0,2},{2,4},{1,3}};
    std::cout << lab::Solution{}.smallestStringWithSwaps("zebra",pairs) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc1202-example.cpp -o /tmp/lc1202-example
/tmp/lc1202-example
```

Kết quả:

```text
aebrz
```

## Kiểm thử và trường hợp biên

Oracle BFS trực tiếp trên các chuỗi, sinh từng phép đổi hợp lệ và lấy
chuỗi nhỏ nhất trong mọi trạng thái đạt được. Nó không dùng DSU hoặc
sắp thành phần. Có **5421** cặp đồ thị/chuỗi: mọi đồ thị trên 1..4 vị trí,
mọi chuỗi trên a/b/c, bao gồm đồ thị rỗng và ký tự lặp. Thêm 200 ca seed cố định.

Biên gồm không có cặp, cặp tự nối/lặp, chuỗi 100000 ký tự với đường nối
toàn bộ vị trí, và 100000 cặp tự nối ở một ký tự. Các ca lớn bảo vệ giới
hạn bộ nhớ, tránh đệ quy sâu và cách xử lý cặp dư. Mọi ca xác minh pairs bất biến.

## Bài tập tự luyện

1. Thay sắp nhóm bằng bảng 26 tần suất và phân tích lại thời gian.
2. Viết cách gom thành phần bằng BFS, đối chiếu với DSU.
3. Nếu mỗi cặp chỉ được dùng một lần, vì sao không còn được hoán vị tùy ý trong thành phần?

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc1202-test
/tmp/lc1202-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc1202-ndebug
/tmp/lc1202-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
