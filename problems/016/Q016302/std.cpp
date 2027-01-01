#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int ch[N][26], last[N], len[N], tot;
int main()
{
    int n, k;
    cin >> n >> k;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        int u = 0;
        for (char x : s)
        {
            int c = x - 'a';
            if (!ch[u][c])
                ch[u][c] = ++tot;
            u = ch[u][c];
            if (last[u] == i - 1)
                ++len[u];
            else
                len[u] = 1;
            last[u] = i;
            ans += max(0, len[u] - k + 1);
        }
    }
    cout << ans;
}
