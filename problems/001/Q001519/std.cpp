#include <bits/stdc++.h>
using namespace std;
int a[5010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, l = 1, r = i, c = 0;
        cin >> x;
        while (l < r)
        {
            int m = (l + r) / 2;
            ++c;
            if (a[m] <= x)
                l = m + 1;
            else
                r = m;
        }
        cout << l << " " << c << "\n";
        for (int j = i; j > l; --j)
            a[j] = a[j - 1];
        a[l] = x;
    }
}
