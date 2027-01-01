#include <bits/stdc++.h>
using namespace std;
int a[5010];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int p = i;
        for (int j = i + 1; j <= n && j - i <= k; ++j)
            if (a[j] < a[p])
                p = j;
        k -= p - i;
        for (int j = p; j > i; --j)
            swap(a[j], a[j - 1]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << a[i];
    }
}
