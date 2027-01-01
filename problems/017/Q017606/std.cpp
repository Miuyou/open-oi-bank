#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int f[N][2];
char s[N], t[N];
int diff(int i, int j)
{
    return s[i] != t[j];
}
int main()
{
    int n;
    cin >> n >> (s + 1) >> (t + 1);
    f[0][1] = N;
    for (int i = 1; i <= n; ++i)
    {
        for (int b = 0; b < 2; ++b)
        {
            f[i][b] = f[i - 1][b] + diff(i, i);
            if (i >= 2)
                f[i][b] = min(f[i][b], f[i - 2][b] + diff(i, i - 1) + diff(i - 1, i));
        }
        if (i >= 3)
        {
            int v = diff(i - 1, i - 2) + diff(i, i - 1) + diff(i - 2, i);
            f[i][1] = min(f[i][1], f[i - 3][0] + v);
        }
    }
    cout << min(f[n][0], f[n][1]);
}
