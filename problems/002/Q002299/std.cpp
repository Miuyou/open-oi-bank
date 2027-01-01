#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int h[N], b[N], l[N], r[N];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i] >> b[i];
        l[i] = 1;
        for (int j = 1; j < i; ++j)
            if (h[j] < h[i])
                l[i] = max(l[i], l[j] + 1);
    }
    for (int i = n; i >= 1; --i)
    {
        r[i] = 1;
        for (int j = i + 1; j <= n; ++j)
            if (h[j] < h[i])
                r[i] = max(r[i], r[j] + 1);
        if (b[i] && l[i] > 1 && r[i] > 1)
            ans = max(ans, l[i] + r[i] - 1);
    }
    cout << (ans ? n - ans : -1);
}
