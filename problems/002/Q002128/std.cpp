#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int p[N * 2], cnt[1 << 16];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        p[i] = p[i - 1] ^ x;
    }
    long long ans = 0;
    for (int i = 1; i < 2 * n; ++i)
    {
        if (i <= n)
            ++cnt[p[i - 1]];
        else
        {
            p[i] = p[n] ^ p[i - n];
            --cnt[p[i - n - 1]];
        }
        ans += cnt[p[i] ^ k];
    }
    cout << ans;
}
