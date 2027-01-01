#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int a[N], p[N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a[i] -= x;
        p[i] = a[i];
    }
    sort(p + 1, p + n + 1);
    for (int i = 1; i <= n; ++i)
        cout << upper_bound(p + 1, p + n + 1, a[i]) - p - 1 << " ";
}
