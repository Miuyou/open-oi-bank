#include <bits/stdc++.h>
using namespace std;
int last[1000010];
int main()
{
    int n, l = 0, r = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        while (k--)
        {
            int x;
            cin >> x;
            int j = last[x];
            if (j && j < i && (!l || i - j < r - l))
                l = j, r = i;
            last[x] = i;
        }
    }
    if (!l)
        cout << -1;
    else
        cout << l << " " << r;
}
