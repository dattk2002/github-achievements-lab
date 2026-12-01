# LeetCode 134: Gas Station — Loại cả đoạn ứng viên bằng tham lam

Nguồn: [LeetCode 134: Gas Station](https://leetcode.com/problems/gas-station/), Medium.
Bài bổ sung ngày **2026-12-01**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::canCompleteCircuit(std::vector<int>& gas, std::vector<int>& cost)`
trả chỉ số bắt đầu để đi đúng một vòng theo chiều tăng chỉ số, hoặc -1
nếu không thể. Xuất phát với bình rỗng, nhận gas tại trạm trước khi trả
cost để đi sang trạm kế. Bình không giới hạn. Hàm giữ nguyên cả hai vector.

Tiền điều kiện: hai vector cùng độ dài `1..100000`, giá trị `0..10000`.
Theo nguồn, nếu tồn tại đáp án thì điểm bắt đầu là duy nhất. Không kiểm
tra điều kiện duy nhất hoặc input ngoài miền trong lời giải chính.

## Tổng nhiên liệu và ứng viên hiện tại

Đặt `delta[i]=gas[i]-cost[i]`. Giữ `total` cho toàn tuyến, `tank` cho đoạn
bắt đầu tại ứng viên `start`. Nếu tank âm ở i, đổi `start=i+1` và đặt tank
về0. Cộng total xuyên suốt, không đặt lại total theo ứng viên.

Sau lượt duyệt, total âm thì không điểm nào đủ nhiên liệu đi hết vòng.
Nếu total không âm, start được giữ lại là đáp án. Chỉ reset khi **âm**,
không reset khi bằng0: bình vừa đủ vẫn là trạng thái hợp lệ.

## Vì sao loại được nhiều điểm bắt đầu?

Khi ứng viên s lần đầu thất bại tại i, mọi tiền tố từ s kết thúc trước i
có tổng không âm. Với mỗi j trong `[s,i]`:

`sum(j..i) = sum(s..i) - sum(s..j-1) < 0`.

Vậy không j nào trong đoạn này đi được tới sau i với bình rỗng; bỏ cả
đoạn không mất đáp án. Start cuối cùng cũng có thể hiểu là vị trí sau
mức nhỏ nhất mới nhất mà tổng tiền tố đạt được khi giảm nghiêm ngặt.

Từ vị trí sau cực tiểu tiền tố, phần tới cuối không âm. Khi vòng qua
đầu mảng, lượng nhiên liệu là total cộng phần chênh lệch với cực tiểu,
vẫn không âm nếu total>=0. Vì vậy ứng viên còn lại đi hết vòng. Nếu start
bị đặt thành n ở bước cuối, tổng tiền tố đã xuống mức âm mới, kéo theo
total<0 và hàm trả -1; không trả chỉ số n trong trường hợp khả thi.

## Độ phức tạp

Một lượt duyệt, **O(n)** thời gian và **O(1)** bộ nhớ phụ. Số dư dùng
`long long`; không mô phỏng lại vòng tròn cho từng điểm bắt đầu.

## Ví dụ tự xây dựng

`gas={1,5,2,1}`, `cost={3,1,3,2}` có delta `{-2,4,-1,-1}`.
Trạm0 thất bại ngay. Bắt đầu ở trạm1, nhiên liệu sau mỗi chặng là
`4,3,2,0`; điểm bắt đầu duy nhất là **1**.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc134-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> gas{1,5,2,1}, cost{3,1,3,2};
    std::cout << lab::Solution{}.canCompleteCircuit(gas,cost) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc134-example.cpp -o /tmp/lc134-example
/tmp/lc134-example
```

Kết quả:

```text
1
```

## Kiểm thử và trường hợp biên

Oracle thử từng điểm và mô phỏng trọn vòng, kiểm tra bình sau từng chặng.
Từ mọi cặp gas/cost độ dài1..5 với giá trị0..2, test giữ **34274** input
không có hoặc có đúng một điểm bắt đầu, loại **32155** input nhiều nghiệm
để tuân thủ bảo đảm nguồn. Thêm **1225** ca seed cố định có cùng điều kiện.

Biên gồm một trạm đủ/thiếu/vừa0, tổng âm, phải vòng qua cuối mảng,
100000 trạm với nghiệm đầu/cuối duy nhất và tổng dữ liệu gần1e9. Mọi ca
kiểm tra input bất biến. Test bắt reset khi tank=0, reset nhầm total,
khởi tạo ứng viên sai và quên kiểm tra tổng nhiên liệu.

## Bài tập tự luyện

1. Viết lại bằng chỉ số cực tiểu của tổng tiền tố và chứng minh tương đương.
2. Nếu bỏ bảo đảm duy nhất, xác định cách liệt kê mọi điểm bắt đầu hợp lệ.
3. Thêm giới hạn dung tích bình: phần chứng minh nào không còn dùng được?

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc134-test
/tmp/lc134-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc134-ndebug
/tmp/lc134-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
