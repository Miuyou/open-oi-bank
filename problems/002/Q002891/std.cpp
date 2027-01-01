#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int tr[N][26], cnt[N], tot;
string s[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        int x = 0;
        for (char c : s[i])
        {
            int k = c - 'a';
            if (!tr[x][k])
                tr[x][k] = ++tot;
            x = tr[x][k];
            cnt[x]++;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = 0, ans = -1;
        for (int j = 0; j < (int)s[i].size(); ++j)
        {
            x = tr[x][s[i][j] - 'a'];
            if (cnt[x] == 1)
            {
                ans = j + 1;
                break;
            }
        }
        printf("%d\n", ans);
    }
}
