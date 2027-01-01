#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int tr[N][26], tot;
int main()
{
    int n, m = 0;
    string s;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        m = max(m, (int)s.size());
        int x = 0;
        for (char c : s)
        {
            int &y = tr[x][c - 'a'];
            if (!y)
                y = ++tot;
            x = y;
        }
    }
    cout << tot * 2 - m + n;
}
