#include <bits/stdc++.h>
using namespace std;
int d[1000010];
bool has[1000010];
int main()
{
    int n, last = 0;
    cin >> n;
    for (int i = 1; i <= n + 1; ++i)
    {
        int x = n + 1;
        if (i <= n)
        {
            cin >> x;
            has[x] = true;
        }
        if (last + 1 < x)
        {
            d[last + 1]++;
            d[x]--;
        }
        last = x;
    }
    int cur = 0, cnt = 0, mn = 0;
    for (int i = 1; i <= n; ++i)
    {
        cur += d[i];
        if (!has[i])
            continue;
        if (!cur)
            cnt++;
        else if (!mn)
            mn = i;
    }
    cout << cnt << " " << mn;
}
