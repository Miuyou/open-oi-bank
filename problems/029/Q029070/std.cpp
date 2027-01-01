#include <bits/stdc++.h>
using namespace std;
int x[105], saved;
int score(int x, int l, int r, int c)
{
    if (x < l)
        return 0;
    if (x > r)
        return x - r;
    return c;
}
void note(int y)
{
    if (y == 0)
        return;
    ++saved;
}
int main()
{
    int n, l, r, s;
    cin >> n >> l >> r >> s;
    int first = 0, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i];
        if (l <= x[i] && x[i] <= r)
        {
            if (cnt == 0)
                first = i;
            ++cnt;
        }
        else if (x[i] > r)
            s -= x[i] - r;
    }
    int c = s / cnt;
    cout << first << ' ' << cnt << '\n';
    cout << "return " << c << ";\n";
    for (int i = 1; i <= n; ++i)
    {
        int y = score(x[i], l, r, c);
        note(y);
        cout << y << (i == n ? '\n' : ' ');
    }
    cout << saved << '\n';
}
