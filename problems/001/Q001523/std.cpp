#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int h[N], k[N], p[N], a[N];
bool cmp(int x, int y)
{
    if (h[x] != h[y])
        return h[x] > h[y];
    if (k[x] != k[y])
        return k[x] > k[y];
    return x > y;
}
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i] >> k[i];
        p[i] = i;
    }
    sort(p + 1, p + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        int x = p[i];
        if (i == 1 || h[x] != h[p[i - 1]])
            m = i - 1;
        if (k[x] > m)
        {
            cout << "NO";
            return 0;
        }
        for (int j = i; j > k[x] + 1; --j)
            a[j] = a[j - 1];
        a[k[x] + 1] = x;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << a[i];
    }
}
