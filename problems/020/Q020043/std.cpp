#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int a[N];
bool earlier(int i, int j)
{
    if (a[i] != a[j])
        return a[i] > a[j];
    return i < j;
}
int main()
{
    int n, j = 0;
    ll h, x = 0, y = 0;
    cin >> n >> h;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        x += a[i];
        y = min(y + a[i], h);
        if (!j && min(x, h) != y)
            j = i;
    }
    if (!j)
    {
        cout << 0;
        return 0;
    }
    vector<int> p;
    for (int i = 1; i < j; ++i)
    {
        if (a[i] > 0)
            p.push_back(i);
    }
    sort(p.begin(), p.end(), earlier);
    ll sum = 0;
    int k = 0;
    while (sum <= h)
        sum += a[p[k++]];
    sort(p.begin(), p.begin() + k);
    cout << j << " " << k + 1 << "\n";
    for (int i = 0; i < k; ++i)
        cout << p[i] << " ";
    cout << j;
}
