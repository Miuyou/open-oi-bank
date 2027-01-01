#include <bits/stdc++.h>
using namespace std;
int a[5010], p[5010];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
    }
    for (int i = 1; i <= n; ++i)
    {
        int k = i;
        for (int j = i + 1; j <= n; ++j)
            if (a[p[j]] < a[p[k]])
                k = j;
        swap(p[i], p[k]);
    }
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            if (a[p[i]] == a[p[j]] && p[i] > p[j])
                ++ans;
    cout << ans;
}
