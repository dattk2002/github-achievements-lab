# LeetCode 2044: Count Number of Maximum Bitwise-OR Subsets — Backtracking theo chỉ số và cắt nhánh bằng OR hậu tố

Nguồn: [LeetCode 2044: Count Number of Maximum Bitwise-OR Subsets](https://leetcode.com/problems/count-number-of-maximum-bitwise-or-subsets/), Medium.
Bài bổ sung ngày **2026-12-02**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::countMaxOrSubsets(std::vector<int>& nums)` đếm tập con
không rỗng có OR lớn nhất. Hai tập được coi khác nếu chọn các **chỉ số**
khác nhau, kể cả khi các giá trị bằng nhau. Hàm giữ nguyên input.

Tiền điều kiện: `1 <= n <= 16`, `1 <= nums[i] <= 100000`.
Không mở rộng sang giá trị 0 hoặc số âm; điều kiện dương giúp loại tập
rỗng trong cách đếm hiện tại. Không xác minh input ngoài miền.

## Mục tiêu OR và cây lựa chọn

OR toàn mảng là target lớn nhất: OR chỉ bật thêm bit, không tắt bit.
Duyệt từng chỉ số với hai nhánh chọn/bỏ, giữ OR hiện tại. Không bỏ qua
phần tử chỉ vì giá trị giống phần tử trước; chúng là hai lựa chọn chỉ số
khác nhau và phải được tính riêng.

Tính thêm `suffix[i]`, OR của mọi phần tử từ i tới cuối. Có hai cách cắt:

- Nếu current đã bằng target, mọi lựa chọn của r chỉ số còn lại đều vẫn
  có OR bằng target, nên trả ngay `2^r`.
- Nếu `current | suffix[i]` còn thiếu bit của target, không hậu tố nào
  bù được; trả 0. Nếu hết chỉ số mà chưa đạt target cũng trả 0.

Ở các trạng thái còn lại, cộng kết quả nhánh chọn và nhánh bỏ.

## Tính đúng đắn và tập rỗng

Mỗi đường đi xác định duy nhất một tập chỉ số, mọi tập đều có một đường
đi tương ứng. Hai nhánh của một chỉ số rời nhau nên cộng kết quả không
đếm trùng. Cắt nhánh đầu đếm chính xác mọi cách hoàn thiện, cắt nhánh sau
chỉ bỏ những tập chắc chắn thiếu bit.

Vì nums[i] dương và n>=1, target>0. Tập rỗng có OR = 0 nên không thể đạt
điều kiện đếm sớm, kể cả tại gốc. Không cần trừ 1 khỏi kết quả. Nếu cho
phép toàn 0, lập luận này sẽ sai và phải thay hợp đồng hoặc cách đếm.

## Độ phức tạp

Xấu nhất duyệt cây chọn/bỏ **O(2^n)**; cắt nhánh chỉ giảm số trạng thái,
không hứa thời gian đa thức. Bộ nhớ phụ **O(n)** cho suffix và stack.
Có tối đa `2^16-1=65535` tập con không rỗng, vừa int. Shift dùng unsigned,
số bit dịch không quá 16; OR có thể dùng tới bit 16 nhưng vẫn vừa int.

## Ví dụ tự xây dựng

`{5,1,4}` có target = 5. Chọn phần tử 5 cho phép chọn/bỏ tùy ý hai phần tử
còn lại, được 4 tập. Không chọn 5 thì phải chọn cả 1 và 4, thêm 1 tập.
Tổng là **5**. Đếm theo chỉ số khác với khử trùng theo giá trị.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc2044-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> values{5,1,4};
    std::cout << lab::Solution{}.countMaxOrSubsets(values) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc2044-example.cpp -o /tmp/lc2044-example
/tmp/lc2044-example
```

Kết quả:

```text
5
```

## Kiểm thử và trường hợp biên

Oracle duyệt mọi bitmask không rỗng và tính OR trực tiếp, không dùng
đệ quy hoặc cắt nhánh. Có **9840** mảng trên 1..3 dài 1..8, cộng 300 mảng
seed cố định trong miền nguồn. Mỗi ca kiểm tra input không bị đổi.

Biên 16 phần tử giống 100000 cho 65535 tập;16 bit độc lập chỉ cho 1 tập.
Ca `{65536,32768,65536}` cho 3, bảo vệ bit 16 và việc không khử trùng các
giá trị bằng nhau. Singleton, target đạt sớm và nhánh thiếu bit đều có
trong bộ vét cạn, bắt đếm tập rỗng hoặc tính sai số lựa chọn hậu tố.

## Bài tập tự luyện

1. Viết DP theo OR hiện tại và so sánh số trạng thái với cây chọn/bỏ.
2. Nếu cho phép giá trị 0, sửa cách loại tập rỗng và bổ sung test nào?
3. Trả một tập chỉ số nhỏ nhất theo thứ tự từ điển có OR=target thay vì chỉ đếm.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc2044-test
/tmp/lc2044-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc2044-ndebug
/tmp/lc2044-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
