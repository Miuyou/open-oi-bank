#include <bits/stdc++.h>
using namespace std;
int f[5010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        for (int j = i; j >= 1; --j)
            f[j] = max(f[j], f[j - 1] + (l <= j && j <= r));
    }
    cout << *max_element(f, f + n + 1);
}
