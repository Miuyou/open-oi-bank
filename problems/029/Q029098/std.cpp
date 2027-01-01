#include <bits/stdc++.h>
using namespace std;
const int M = 100 + 5;
string s[M], result[M];
int cnt[M];
bool removed[M];
int main()
{
    int n, m;
    char type;
    cin >> n >> m >> type;
    for (int j = 1; j <= m; ++j)
    {
        cin >> s[j];
        result[j] = s[j];
        for (int i = 0; i < n; ++i)
        {
            if (s[j][i] == '1')
                ++cnt[j];
            if (type == 'O')
                result[j][i] = s[j][i] == '1' ? '0' : '1';
        }
    }
    for (int j = 1; j <= m; ++j)
        for (int k = 1; k <= m; ++k)
        {
            if (cnt[k] >= cnt[j])
                continue;
            bool subset = true;
            for (int i = 0; i < n; ++i)
                if (s[k][i] == '1' && s[j][i] == '0')
                {
                    subset = false;
                    break;
                }
            if (subset)
                removed[j] = true;
        }
    for (int i = 0; i < n; ++i)
    {
        int best = 0;
        for (int j = 1; j <= m; ++j)
        {
            if (removed[j] || s[j][i] == '0')
                continue;
            if (!best || cnt[j] < cnt[best] ||
                (cnt[j] == cnt[best] && result[j] < result[best]))
                best = j;
        }
        if (!best)
            cout << "-1\n";
        else
            cout << result[best] << "\n";
    }
}
