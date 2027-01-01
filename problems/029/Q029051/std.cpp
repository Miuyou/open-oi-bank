#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], id[N];

int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        id[i] = i;
    }
    for (int l = 1; l <= n;)
    {
        int r = l;
        if (l < n && a[l] > a[l + 1])
        {
            while (r < n && a[r] > a[r + 1])
                ++r;
            reverse(id + l, id + r + 1);
        }
        else
        {
            while (r < n && a[r] <= a[r + 1])
                ++r;
        }
        int t = max(r, min(n, l + k - 1));
        for (int i = r + 1; i <= t; ++i)
        {
            int j = i;
            while (j > l && a[id[j - 1]] > a[i])
            {
                id[j] = id[j - 1];
                --j;
            }
            id[j] = i;
        }
        cout << r << " " << t;
        for (int i = l; i <= t; ++i)
            cout << " " << id[i];
        cout << "\n";
        l = t + 1;
    }
}
