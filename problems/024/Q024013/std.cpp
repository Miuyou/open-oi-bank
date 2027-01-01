#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int last[N], gear[N];
int main()
{
    int n, l = 1, best = 0, cnt = 0;
    cin >> n;
    for (int r = 1; r <= n; ++r)
    {
        int x, y;
        cin >> x >> y;
        if (last[x] >= l && gear[x] != y)
            l = last[x] + 1;
        last[x] = r;
        gear[x] = y;
        int len = r - l + 1;
        if (len > best)
        {
            best = len;
            cnt = 1;
        }
        else if (len == best)
            ++cnt;
    }
    cout << best << " " << cnt;
}
