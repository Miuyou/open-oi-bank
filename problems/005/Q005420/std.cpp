#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int tr[N][2], cnt[N], ed[N], tot;
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        int x = 0, ans = 0;
        for (char c : s)
        {
            ans += ed[x];
            int y = c - '0';
            if (!tr[x][y])
                tr[x][y] = ++tot;
            x = tr[x][y];
            cnt[x]++;
        }
        cout << ans + cnt[x] - 1 << "\n";
        ed[x]++;
    }
}
