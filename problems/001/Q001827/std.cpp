#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int P = 1000000007;
int a[N], fa[N], cnt[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &fa[i]);
        ++cnt[fa[i]];
    }
    for (int i = 1; i <= k; ++i)
        scanf("%d", &a[i]);
    bool ok = a[1] == 1;
    int j = 1;
    for (int i = 2; i <= k && ok; ++i)
    {
        while (j < i && !cnt[a[j]])
            ++j;
        if (j == i || fa[a[i]] != a[j])
            ok = false;
        else
            --cnt[a[j]];
    }
    if (!ok)
    {
        cout << 0;
        return 0;
    }
    long long ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int x = 2; x <= cnt[i]; ++x)
            ans = ans * x % P;
    }
    cout << ans;
}
