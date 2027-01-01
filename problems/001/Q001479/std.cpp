#include <bits/stdc++.h>
using namespace std;
int s[1030][1030];
string ans;
void work(int r, int c, int d)
{
    int cnt = s[r + d][c + d] - s[r][c + d] - s[r + d][c] + s[r][c];
    if (cnt == 0 || cnt == d * d)
    {
        ans += cnt ? '1' : '0';
        return;
    }
    ans += 'X';
    int h = d / 2;
    work(r, c, h);
    work(r, c + h, h);
    work(r + h, c, h);
    work(r + h, c + h, h);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        string a;
        cin >> a;
        for (int j = 1; j <= n; ++j)
            s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + a[j - 1] - '0';
    }
    work(0, 0, n);
    cout << ans;
}
