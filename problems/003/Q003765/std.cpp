#include <bits/stdc++.h>
using namespace std;
vector<int> border(const string &s)
{
    int n = s.size();
    vector<int> f(n + 1);
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[i] != s[j])
            j = f[j];
        if (s[i] == s[j])
            ++j;
        f[i + 1] = j;
    }
    return f;
}
const int N = 500010;
int tr[N][26], state[N], cnt[N];
int main()
{
    string p, s;
    cin >> p >> s;
    int m = p.size(), top = 0;
    vector<int> f = border(p);
    for (int j = 0; j <= m; ++j)
        for (int c = 0; c < 26; ++c)
        {
            if (j < m && p[j] == 'a' + c)
                tr[j][c] = j + 1;
            else if (j)
                tr[j][c] = tr[f[j]][c];
        }
    for (int i = 0; i < (int)s.size(); ++i)
    {
        if (s[i] == '-')
        {
            if (top)
                --top;
        }
        else
        {
            state[top + 1] = tr[state[top]][s[i] - 'a'];
            cnt[top + 1] = cnt[top] + (state[top + 1] == m);
            ++top;
        }
        if (i)
            cout << " ";
        cout << cnt[top];
    }
}
