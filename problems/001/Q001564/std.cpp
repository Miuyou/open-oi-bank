#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, w, b, a[N], del[N];
bool check(int x)
{
    fill(del + 1, del + n + 1, 0);
    int left = b, s = 0;
    for (int i = 1; i <= n; ++i)
    {
        s -= del[i];
        int t = x - a[i] - s;
        if (t <= 0)
            continue;
        if (t > left)
            return false;
        left -= t;
        s += t;
        if (i + w <= n)
            del[i + w] = t;
    }
    return true;
}
int main()
{
    cin >> n >> w >> b;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int l = *min_element(a + 1, a + n + 1), r = l + b;
    while (l < r)
    {
        int mid = l + (r - l + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
