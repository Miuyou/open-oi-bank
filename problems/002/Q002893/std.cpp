#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int tr[N][26], cnt[N], tot;
int main()
{
    int n, m;
    cin >> n >> m;
    long long ans = 0;
    for (int i = 1; i <= n + m; ++i)
    {
        string s;
        cin >> s;
        int x = 0;
        for (char c : s)
        {
            int k = c - 'a';
            if (i <= n)
            {
                if (!tr[x][k])
                    tr[x][k] = ++tot;
                x = tr[x][k];
                cnt[x]++;
            }
            else
            {
                x = tr[x][k];
                if (!x)
                    break;
                ans += cnt[x];
            }
        }
    }
    cout << ans;
}
