#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    int t = 0, p = 0, cnt = 0, best = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        t = max(t, x);
        if (t == i)
        {
            cnt++;
            best = max(best, i - p);
            p = i;
        }
    }
    cout << cnt << " " << best;
}
