#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k, p, q, r, a, b;
    string s;
    cin >> n >> k >> p >> q >> r >> a >> b >> s;
    double x = p / 100.0, y = 0;
    for (int i = 0; i < k; ++i)
    {
        double u = x * (s[i] == '1' ? q : 100 - q);
        double v = (1 - x) * (s[i] == '1' ? r : 100 - r);
        y = u / (u + v);
        x = (y * a + (1 - y) * b) / 100;
    }
    double f = 1, g = 1;
    for (int i = n - 1; i >= k; --i)
    {
        double u = f * (s[i] == '1' ? q : 100 - q);
        double v = g * (s[i] == '1' ? r : 100 - r);
        double c = a * u + (100 - a) * v, d = b * u + (100 - b) * v;
        f = c / (c + d);
        g = d / (c + d);
    }
    printf("%.12f\n", y * f / (y * f + (1 - y) * g));
}
