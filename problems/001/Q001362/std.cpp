#include <bits/stdc++.h>
using namespace std;
int a[200005];

int main()
{
    int n, l = 1, r = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i] < a[l])
            l = i;
        if (a[i] >= a[r])
            r = i;
    }
    cout << l << ' ' << r << '\n';
    swap(a[l], a[r]);
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << ' ';
        cout << a[i];
    }
}
