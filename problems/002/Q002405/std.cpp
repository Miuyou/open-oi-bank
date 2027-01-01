#include <bits/stdc++.h>
using namespace std;
const int N = 355;
long long f[N][N], s[N], c[N];
int p[N][N];
bool first = true;
void print(int l, int r)
{
    if (l == r)
        return;
    int k = p[l][r];
    if (!first)
        cout << " ";
    first = false;
    cout << k;
    print(l, k);
    print(k + 1, r);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int i = 1; i < n; ++i)
        cin >> c[i];
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = 1LL << 60;
            for (int k = l; k < r; ++k)
            {
                long long x = f[l][k] + f[k + 1][r] + c[k] * min(s[k] - s[l - 1], s[r] - s[k]);
                if (x < f[l][r])
                {
                    f[l][r] = x;
                    p[l][r] = k;
                }
            }
        }
    }
    cout << f[1][n] << "\n";
    print(1, n);
}
