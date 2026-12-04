#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int countPrimes(int n)
{
    if (n <= 2)
        return 0;
    bool *la_so_nto = new bool[n];
    for (int i = 2; i < n; i++)
        la_so_nto[i] = true;

    for (int p = 2; p * p < n; p++)
    {
        if (la_so_nto[p])
        {
            for (int i = p * p; i < n; i += p)
            {
                la_so_nto[i] = false;
            }
        }
    }

    int dem = 0;
    for (int i = 2; i < n; i++)
    {
        if (la_so_nto[i])
            dem++;
    }
    free(la_so_nto);
    return dem;
}

int main()
{
    int n;
    printf("Nhap so nguyen n: ");
    scanf("%d", &n); // Lệnh nhập n từ bàn phím

    printf("So luong so nguyen to nho hon %d la: %d\n", n, countPrimes(n));

    return 0;
}
