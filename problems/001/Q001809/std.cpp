#include <bits/stdc++.h>
using namespace std;
const int N = 600 + 10;
char a[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j < i; ++j)
        {
            int c = 0;
            for (int k = 0; k < m; ++k)
                c += a[i][k] == '1' && a[j][k] == '1';
            ans += c * (c - 1) / 2;
        }
    }
    cout << ans;
}
