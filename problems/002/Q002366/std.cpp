#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int j = 1; j <= c; ++j)
        f[j] = -1;
    for (int i = 1; i <= n; ++i)
    {
        int w, k;
        cin >> w >> k;
        for (int j = 0; j <= c; ++j)
        {
            if (f[j] >= 0)
                f[j] = k;
            else if (j >= w && f[j - w] > 0)
                f[j] = f[j - w] - 1;
        }
    }
    int len = 0, best = 0, l = 0, r = 0;
    for (int j = 1; j <= c; ++j)
    {
        if (f[j] < 0)
            len = 0;
        else
            len++;
        if (len > best)
        {
            best = len;
            l = j - len + 1;
            r = j;
        }
    }
    cout << l << " " << r;
}
