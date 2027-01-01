#include <bits/stdc++.h>
using namespace std;
int to[3010], cnt[3010];
int main()
{
    int n, m;
    string s;
    cin >> n >> m >> s;
    while (m--)
    {
        fill(cnt, cnt + n, 0);
        for (int i = 0; i < n; ++i)
        {
            to[i] = -1;
            if (s[i] == '.')
                continue;
            int j = i + (s[i] == 'L' ? -1 : 1);
            if (j >= 0 && j < n && s[j] == '.')
            {
                to[i] = j;
                cnt[j]++;
            }
        }
        for (int i = 0; i < n; ++i)
            if (to[i] != -1 && cnt[to[i]] == 1)
                swap(s[i], s[to[i]]);
    }
    cout << s;
}
