#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int d[N], e[N], n;
string s;
void build()
{
    n = s.size();
    for (int i = 0, l = 0, r = -1; i < n; ++i)
    {
        int k = i > r ? 1 : min(d[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k])
            k++;
        d[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k + 1;
            r = i + k - 1;
        }
    }
    for (int i = 0, l = 0, r = -1; i < n; ++i)
    {
        int k = i > r ? 0 : min(e[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k])
            k++;
        e[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k;
            r = i + k - 1;
        }
    }
}
int lg[N];
struct table
{
    int f[18][N];
    void init(int a[])
    {
        copy(a, a + n, f[0]);
        for (int k = 1; (1 << k) <= n; ++k)
            for (int i = 0; i + (1 << k) <= n; ++i)
                f[k][i] = max(f[k - 1][i], f[k - 1][i + (1 << (k - 1))]);
    }
    int get(int l, int r)
    {
        int k = lg[r - l + 1];
        return max(f[k][l], f[k][r - (1 << k) + 1]);
    }
    int solve(int l, int r, int odd)
    {
        int a = 0, b = (r - l + 1 + odd) / 2;
        while (a < b)
        {
            int k = (a + b + 1) / 2;
            if (get(l + k - odd, r - k + 1) >= k)
                a = k;
            else
                b = k - 1;
        }
        return a * 2 - odd;
    }
} A, B;
int main()
{
    int q;
    cin >> s >> q;
    build();
    for (int i = 2; i <= n; ++i)
        lg[i] = lg[i / 2] + 1;
    A.init(d);
    B.init(e);
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        --l;
        --r;
        printf("%d\n", max(A.solve(l, r, 1), B.solve(l, r, 0)));
    }
}
