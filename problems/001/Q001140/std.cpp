#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, t, k;
    cin >> n >> t >> k;
    int ready = 1, cnt = 0, last = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (i < ready)
            continue;
        if (x >= t)
        {
            ++cnt;
            last = i;
            ready = i + k + 1;
        }
    }
    cout << cnt << ' ' << last;
}
