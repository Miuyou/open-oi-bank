#include <bits/stdc++.h>
using namespace std;
int a[2010], p[2010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
    }
    for (int t = 1; t <= q; ++t)
    {
        int d, c = 0;
        cin >> d;
        for (int i = d + 1; i <= n; ++i)
        {
            int x = p[i], j = i;
            while (j > d && a[p[j - d]] > a[x])
            {
                p[j] = p[j - d];
                j -= d;
                ++c;
            }
            p[j] = x;
        }
        if (t > 1)
            cout << " ";
        cout << c;
    }
    cout << "\n";
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << p[i];
    }
}
