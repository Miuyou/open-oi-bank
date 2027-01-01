#include <bits/stdc++.h>
using namespace std;
int a[5010], p[5010];
int main()
{
    int n, ans = 0;
    long long k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
    }
    for (int i = 2; i <= n && k; ++i)
        for (int j = i; j > 1 && a[p[j]] < a[p[j - 1]]; --j)
        {
            swap(p[j], p[j - 1]);
            if (--k == 0)
            {
                ans = i;
                break;
            }
        }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << p[i];
    }
}
