#include <stdio.h>
#include <math.h>
#include <stdbool.h>

// 1. Kiểm tra SNT ngắn gọn
bool laSoNguyenTo(int n)
{
    if (n < 2)
        return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0)
            return false;
    return true;
}

// 2. Đếm ước tối ưu bằng căn bậc hai (chạy cực nhanh với n lớn)
int demSoLuongUoc(int n)
{
    int dem = 0;
    for (int i = 1; i * i <= n; i++)
        if (n % i == 0)
            dem += (i * i == n) ? 1 : 2;
    return n > 0 ? dem : 0;
}

// 3. Tìm số chẵn lớn hơn gần nhất (dùng toán học, không dùng if-else)
int timSoChanGanNhat(int n)
{
    return n + 2 - (n % 2 != 0);
}

// 4. Kiểm tra số chính phương (1 dòng code)
bool laSoChinhPhuong(int n)
{
    return n >= 0 && (int)sqrt(n) * (int)sqrt(n) == n;
}

// 5. Tính tổng cấp số cộng chia hết cho x (không dùng vòng lặp, độ phức tạp O(1))
int tinhTongChiaHetChoX(int n, int x)
{
    if (x <= 0 || n <= x)
        return 0;
    int m = (n - 1) / x;        // Số lượng số chia hết cho x và nhỏ hơn n
    return x * m * (m + 1) / 2; // Công thức tổng cấp số cộng
}

int main()
{
    int n, x;
    printf("Nhap n: ");
    scanf("%d", &n);

    printf("%d %s la SNT\n", n, laSoNguyenTo(n) ? "" : "khong");
    printf("So uoc: %d\n", demSoLuongUoc(n));
    printf("So chan > n gan nhat: %d\n", timSoChanGanNhat(n));
    printf("%d %s la so chinh phuong\n", n, laSoChinhPhuong(n) ? "" : "khong");

    printf("\nNhap x: ");
    scanf("%d", &x);
    printf("Tong chia het cho %d: %d\n", x, tinhTongChiaHetChoX(n, x));
    return 0;
}
