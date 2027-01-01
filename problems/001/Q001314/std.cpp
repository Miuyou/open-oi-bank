#include <bits/stdc++.h>
using namespace std;
string x[125], y[125], z[125];
int u[125][125], v[125][125], w[125][125];

bool allowed(int i, int j, int k)
{
    return x[i][j] == '1' && y[i][k] == '1' && z[j][k] == '1';
}
bool check(string s[], int cnt[][125], int a, int b)
{
    for (int i = 0; i < a; ++i)
    {
        for (int j = 0; j < b; ++j)
            if (s[i][j] == '1' && !cnt[i][j])
                return false;
    }
    return true;
}
int main()
{
    int a, b, c, sum = 0, need = 0;
    cin >> a >> b >> c;
    for (int i = 0; i < a; ++i)
        cin >> x[i];
    for (int i = 0; i < a; ++i)
        cin >> y[i];
    for (int i = 0; i < b; ++i)
        cin >> z[i];
    for (int i = 0; i < a; ++i)
    {
        for (int j = 0; j < b; ++j)
        {
            for (int k = 0; k < c; ++k)
                if (allowed(i, j, k))
                {
                    ++sum;
                    ++u[i][j];
                    ++v[i][k];
                    ++w[j][k];
                }
        }
    }
    if (!check(x, u, a, b) || !check(y, v, a, c) || !check(z, w, b, c))
    {
        cout << -1;
        return 0;
    }
    for (int i = 0; i < a; ++i)
    {
        for (int j = 0; j < b; ++j)
        {
            for (int k = 0; k < c; ++k)
                if (allowed(i, j, k))
                {
                    if (u[i][j] == 1 || v[i][k] == 1 || w[j][k] == 1)
                        ++need;
                }
        }
    }
    cout << sum << ' ' << need;
}
