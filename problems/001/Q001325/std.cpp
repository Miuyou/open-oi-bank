#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
struct Field
{
    int type;
    long long offset;
};
vector<Field> field[N];
long long width[N];
int unit[N];

long long up(long long x, int a)
{
    return (x + a - 1) / a * a;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        char op;
        cin >> op;
        if (op == 'B')
        {
            cin >> width[i] >> unit[i];
            continue;
        }
        int k;
        cin >> k;
        while (k--)
        {
            int t;
            cin >> t;
            unit[i] = max(unit[i], unit[t]);
            if (op == 'S')
            {
                long long p = up(width[i], unit[t]);
                field[i].push_back({t, p});
                width[i] = p + width[t];
            }
            else
            {
                field[i].push_back({t, 0});
                width[i] = max(width[i], width[t]);
            }
        }
        width[i] = up(width[i], unit[i]);
    }
    while (q--)
    {
        int r, d;
        long long p = 0;
        cin >> r >> d;
        while (d--)
        {
            int j;
            cin >> j;
            Field x = field[r][j - 1];
            p += x.offset;
            r = x.type;
        }
        cout << p << ' ' << width[r] << '\n';
    }
}
