#include <bits/stdc++.h>
using namespace std;
const int N = 1210;
long long w[N][N];
int n;
bool check(int l, int r)
{
    if (l > 1 && w[l - 1][r] < w[l][r])
        return false;
    if (r < n && w[l][r + 1] < w[l][r])
        return false;
    if (l < r && w[l + 1][r] > w[l][r])
        return false;
    if (l < r && w[l][r - 1] > w[l][r])
        return false;
    for (int i = l - 1; i <= l; ++i)
    {
        for (int j = r - 1; j <= r; ++j)
        {
            if (i < 1 || i >= j || j >= n)
                continue;
            if (w[i][j] + w[i + 1][j + 1] > w[i][j + 1] + w[i + 1][j])
                return false;
        }
    }
    return true;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int h = 1; h <= n; ++h)
    {
        for (int i = 1; i + h - 1 <= n; ++i)
            cin >> w[i][i + h - 1];
    }
    while (q--)
    {
        int l, r;
        long long v;
        cin >> l >> r >> v;
        swap(w[l][r], v);
        cout << check(l, r) << "\n";
        swap(w[l][r], v);
    }
}
