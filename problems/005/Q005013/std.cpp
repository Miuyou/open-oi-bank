#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= k; ++i)
    {
        vector<int> v;
        for (int j = i; j <= n; j += k)
            v.push_back(a[j]);
        sort(v.begin(), v.end());
        int p = 0;
        for (int j = i; j <= n; j += k)
            a[j] = v[p++];
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i] << " ";
}
