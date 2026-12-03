# LeetCode 853: Car Fleet — Duyệt từ xe trước và so thời gian bằng phân số

Nguồn: [LeetCode 853: Car Fleet](https://leetcode.com/problems/car-fleet/), Medium.
Bài bổ sung ngày **2026-12-03**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::carFleet(int target, std::vector<int>& position,
std::vector<int>& speed)` đếm số đoàn xe tới đích. Xe không vượt nhau;
xe sau bắt kịp sẽ đi cùng tốc độ đoàn phía trước. Bắt kịp **đúng tại
đích** vẫn là cùng một đoàn. Một xe riêng lẻ cũng là một đoàn.
Hai input được giữ nguyên và thứ tự đầu vào có thể tùy ý.

Tiền điều kiện: hai mảng cùng độ dài `1 <= n <= 100000`;
`1 <= target <= 1000000`, vị trí khác nhau và nằm trong `[0,target)`;
`1 <= speed[i] <= 1000000`. Không xác minh ngoài miền.

## Duyệt xe từ trước về sau

Sao chép các cặp (vị trí, tốc độ), sắp theo vị trí giảm dần. Xe đầu
không bị ai cản nên thời gian tới đích là `(target - position) / speed`.
Giữ thời gian tới đích của đoàn cuối cùng đã xử lý, tức đoàn gần xe
đang xét nhất ở phía trước.

Nếu thời gian tự do của xe hiện tại lớn hơn thời gian của đoàn đó, nó
không bắt kịp và tạo đoàn mới. Nếu nhỏ hơn hoặc bằng, xe nhập đoàn phía
trước; giữ thời gian của đoàn. So sánh `distance * fleetSpeed` với
`fleetDistance * speed` bằng `long long`, không chia số thực. Dấu bằng
thuộc trường hợp nhập đoàn.

## Vì sao chỉ cần đoàn gần nhất?

Sau mỗi bước, các xe đã xét được chia đúng thành các đoàn theo vị trí.
Xe tiếp theo chỉ có thể gặp đoàn gần nhất trước, vì không được vượt.
Nếu tới đích muộn hơn đoàn đó khi chạy tự do, nó không bắt được đoàn:
đoàn đi theo xe dẫn đầu với tốc độ không đổi. Nếu tới sớm hơn hoặc bằng,
hai quỹ đạo gặp nhau trước hoặc tại đích, rồi xe sau phải theo đoàn.

Các đoàn xa hơn đã được xử lý; đoàn mới phía sau có thời gian tới đích
lớn hơn đoàn gần nhất nên cũng không thể nhập đoàn phía trước nó. Do đó
bất biến được giữ, và số đoàn cuối cùng là kết quả cần tìm.

## Độ phức tạp và số học

Sắp xếp dùng **O(n log n)** thời gian; lượt duyệt O(n). Bộ nhớ phụ
**O(n)** để sao chép xe, cộng stack sắp xếp O(log n). Khoảng cách và tốc
độ không quá 1000000, nên tích chéo tối đa `10^12`, vừa `long long`.
Phải nâng kiểu **trước khi nhân**; giữ riêng tử/mẫu tránh sai số ở hai
thời gian rất gần nhau.

## Ví dụ tự xây dựng

Đích 12, vị trí `{9,3,0,6}`, tốc độ `{1,3,2,2}`. Ba xe tại 9, 6, 3
đều có thời gian tự do 3 nên gặp nhau tại đích và tính một đoàn. Xe tại
0 cần 6 đơn vị thời gian, tạo đoàn thứ hai. Kết quả là 2.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc853-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> position{9,3,0,6}, speed{1,3,2,2};
    std::cout << lab::Solution{}.carFleet(12,position,speed) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc853-example.cpp -o /tmp/lc853-example
/tmp/lc853-example
```

Kết quả với implementation này:

```text
2
```

## Kiểm thử và trường hợp biên

Oracle mô phỏng vị trí và việc nhập đoàn theo từng bước thời gian 1/6,
với tốc độ giới hạn 1..3 trong phần vét cạn. Tọa độ được nhân 6, mỗi
bước cộng tốc độ bằng số nguyên. Xe dẫn đầu của mỗi đoàn vẫn đi trên
quỹ đạo gốc; giao điểm của các quỹ đạo có thời gian nguyên hoặc nửa
nguyên, còn thời gian đến đích có mẫu 1, 2 hoặc 3. Vì vậy lưới 1/6 là
chính xác trong miền oracle này, không phải phép xấp xỉ tùy chọn.

Tại mỗi bước, gộp từ trước về sau **trước khi** loại đoàn tới đích.
Vét cạn **5454** kịch bản: target từ 1 tới 6, mọi tập vị trí không rỗng,
mọi tốc độ 1..3; xoay/đảo thứ tự input để kiểm tra việc sắp cặp xe đúng.
Oracle không dùng so sánh thời gian tới đích của lời giải.

Thêm hai phân số gần nhau với target = 1000000 và tốc độ gần 1000000
để kiểm tra tích chéo; n = 100000 xe cùng tốc độ cho 100000 đoàn, còn
chọn tốc độ bằng khoảng cách tới đích cho một đoàn. Mọi ca xác nhận
hai input không bị đổi. Oracle mô phỏng chỉ dùng cho miền nhỏ trên;
các biên lớn có kết quả dựng trực tiếp.

## Bài tập tự luyện

1. Trả danh sách ID của từng đoàn, giữ liên hệ sau khi sắp xe.
2. Đổi quy tắc để gặp đúng tại đích không nhập đoàn; sửa so sánh và test.
3. Viết mô phỏng theo sự kiện với phân số chính xác cho tốc độ bất kỳ.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc853-test
/tmp/lc853-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc853-ndebug
/tmp/lc853-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dựa vào `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
