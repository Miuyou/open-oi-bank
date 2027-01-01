#include <bits/stdc++.h>
using namespace std;
bool has[200005];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    int p = 1, cnt = 0, lost = 0;
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x;
        if (x < p || has[x])
            continue;
        if (x == p)
        {
            ++p;
            while (p <= n && has[p])
            {
                has[p] = false;
                --cnt;
                ++p;
            }
        }
        else if (cnt < k)
        {
            has[x] = true;
            ++cnt;
        }
        else
            ++lost;
    }
    cout << p - 1 << ' ' << lost;
}
