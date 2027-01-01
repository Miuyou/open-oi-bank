#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s, p;
    cin >> s >> p;
    int n = s.size(), m = p.size(), ans = 0;
    for (int i = 0; i < n; ++i)
    {
        for (int d = 1; d < n; ++d)
        {
            int k = i, j = 0;
            while (j < m)
            {
                if (j > 0 && k == i)
                    break;
                if (s[k] != p[j])
                    break;
                ++j;
                k += d;
                if (k >= n)
                    k -= n;
            }
            if (j == m)
                ++ans;
        }
    }
    cout << ans;
}
