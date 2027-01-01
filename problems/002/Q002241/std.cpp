#include <bits/stdc++.h>
using namespace std;
const int N = 300010, P = 1000000007;
int cnt[N], days[N];
long long ways[N];
int main()
{
    int n, m;
    cin >> n >> m;
    long long ans = 1;
    fill(ways + 1, ways + m + 1, 1);
    for (int i = 1; i <= n; ++i)
    {
        int k;
        scanf("%d", &k);
        ans = ans * k % P;
        vector<int> used;
        while (k--)
        {
            int x;
            scanf("%d", &x);
            if (!cnt[x])
                used.push_back(x);
            ++cnt[x];
        }
        for (int j : used)
        {
            ways[j] = ways[j] * cnt[j] % P;
            ++days[j];
            cnt[j] = 0;
        }
    }
    for (int j = 1; j <= m; ++j)
        if (days[j] == n)
            ans = (ans - ways[j] + P) % P;
    cout << ans << "\n";
}
