#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int p[N], cnt[N];
bool vis[N];
vector<int> len;
int main()
{
    int n, tot = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        int d = 0;
        for (int j = i; !vis[j]; j = p[j])
        {
            d++;
            vis[j] = true;
        }
        if (!cnt[d]++)
            len.push_back(d);
        tot++;
    }
    long long ans = -tot;
    for (int a : len)
        for (int b : len)
            ans += 1LL * cnt[a] * cnt[b] * gcd(a, b);
    cout << ans;
}
