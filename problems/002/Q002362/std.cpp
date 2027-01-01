#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int f[N];
int main()
{
    int n, c;
    cin >> n >> c;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        for (int j = w; j <= c; ++j)
            f[j] = min(2, f[j] + f[j - w]);
    }
    int cnt[3] = {};
    for (int j = 1; j <= c; ++j)
        ++cnt[f[j]];
    cout << cnt[0] << " " << cnt[1] << " " << cnt[2];
}
