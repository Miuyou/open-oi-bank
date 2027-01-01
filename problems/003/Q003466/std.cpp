#include <bits/stdc++.h>
using namespace std;
double f[2505];
int main()
{
    int k, p, q;
    cin >> k >> p >> q;
    double a = p / 100.0, b = q / 100.0;
    double d = a * b / (a * b + (1 - a) * (1 - b));
    for (int j = 0; j < k; ++j)
        f[j] = 1;
    for (int i = k - 1; i >= 0; --i)
    {
        for (int j = k - 1; j >= 0; --j)
        {
            if (i == k - 1 && j == k - 1)
                f[j] = d;
            else
            {
                double r = (i + j) % 2 ? b : a;
                f[j] = r * f[j] + (1 - r) * f[j + 1];
            }
        }
    }
    printf("%.12f\n", f[0]);
}
