# LeetCode 189: Rotate Array — Ba phép đảo để xoay tại chỗ

Nguồn: [LeetCode 189: Rotate Array](https://leetcode.com/problems/rotate-array/), Medium.
Bài bổ sung ngày **2026-12-02**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::rotate(std::vector<int>& nums, int k)` xoay vector sang
phải k bước và sửa trực tiếp vector. Phần tử cuối vòng ra đầu; thứ tự
vòng tròn và các giá trị được giữ nguyên. Lời giải dùng O(1) bộ nhớ phụ.

Tiền điều kiện: độ dài 1..100000, `0 <= k <= 100000`, phần tử thuộc miền
int32 có dấu. Không truyền vector rỗng hoặc k âm; hàm không xác minh input
ngoài hợp đồng. Không cộng/trừ các giá trị phần tử để thực hiện phép đổi.

## Chuẩn hóa và ba lần đảo

Xoay đúng n bước trả về vị trí ban đầu, nên chỉ cần `shift=k%n`.
Nếu shift=0, trả ngay. Nếu không, đảo toàn vector, đảo đoạn đầu dài shift,
rồi đảo đoạn còn lại. `std::reverse` thao tác trên iterator và đổi phần
tử tại chỗ, không tạo vector kết quả mới.

## Chứng minh bằng hai khối

Chia mảng ban đầu thành AB, trong đó B gồm shift phần tử cuối. Đích là BA.
Đảo toàn bộ cho `reverse(B) reverse(A)`. Hai lần đảo riêng từng đoạn khôi
phục B và A, tạo đúng BA. Cách này không phụ thuộc giá trị hay việc các
phần tử có bằng nhau không.

Tương đương, phần tử cũ tại i đi tới `(i+shift)%n`. Đây cũng là công thức
oracle trong test, không phải cách cấp phát bộ nhớ của lời giải chính.

## Độ phức tạp

Ba lượt đảo có tổng số thao tác O(n), nên thời gian xấu nhất **O(n)**,
bộ nhớ phụ **O(1)**. Khi shift=0 chỉ tốn O(1). Chỉ số được tính bằng
size_t, k không âm và n dương bảo đảm phép modulo hợp lệ. Các số INT_MIN
và INT_MAX chỉ được hoán đổi, không tham gia số học có nguy cơ tràn.

## Ví dụ tự xây dựng

`{4,9,2,7,1}`, k = 2 có A=`{4,9,2}` và B=`{7,1}`.
Kết quả là **`{7,1,4,9,2}`**. Với k = 7 trên cùng vector, shift cũng bằng 2.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc189-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> values{4,9,2,7,1};
    lab::Solution{}.rotate(values,2);
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << values[i];
    }
    std::cout << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc189-example.cpp -o /tmp/lc189-example
/tmp/lc189-example
```

Kết quả:

```text
7 1 4 9 2
```

## Kiểm thử và trường hợp biên

Oracle tạo vector mới và đặt từng phần tử cũ vào chỉ số đích, không dùng
phép đảo. Có **167304** cặp mảng/k: mọi mảng trên -1/0/1 dài 1..8,
k từ 0 đến 2n+1. Thêm 500 ca seed cố định với k không quá 100000.

Biên gồm singleton, k = 0, k chia hết cho n, k lớn hơn n, phần tử âm/trùng
và cực trị int. Dãy 100000 phần tử được xoay tại các biên; độ dài 99999
với k = 100000 kiểm tra phép chuẩn hóa. Test hành vi không chứng minh bộ
nhớ O(1); tính chất đó đến từ ba phép đảo tại chỗ trong mã và lập luận trên.

## Bài tập tự luyện

1. Viết lời giải di chuyển theo chu kỳ chỉ số và liên hệ với gcd(n,k).
2. Đổi thành xoay trái và suy ra số bước xoay phải tương đương.
3. Nếu input là linked list, thuật toán ba lần đảo vector có còn phù hợp không?

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc189-test
/tmp/lc189-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc189-ndebug
/tmp/lc189-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
