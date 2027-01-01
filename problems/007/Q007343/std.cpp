#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
int m, p, a[8], pi[26], go[26][2];
long long n;
char s[26];
struct Mat
{
    long long a[25][25];
};
Mat mul(const Mat &a, const Mat &b)
{
    Mat c = {};
    for (int i = 0; i < m; ++i)
        for (int k = 0; k < m; ++k)
            if (a.a[i][k])
                for (int j = 0; j < m; ++j)
                    c.a[i][j] = (c.a[i][j] + a.a[i][k] * b.a[k][j]) % mod;
    return c;
}
int main()
{
    cin >> n >> p >> s;
    m = strlen(s);
    for (int i = 0; i < p; ++i)
        cin >> a[i];
    for (int i = 1; i < m; ++i)
    {
        int j = pi[i - 1];
        while (j && s[i] != s[j])
            j = pi[j - 1];
        if (s[i] == s[j])
            j++;
        pi[i] = j;
    }
    for (int i = 0; i < m; ++i)
        for (int c = 0; c < 2; ++c)
        {
            int j = i;
            while (j && s[j] != '0' + c)
                j = pi[j - 1];
            if (s[j] == '0' + c)
                j++;
            go[i][c] = j;
        }
    Mat step[8] = {}, cyc = {}, ans = {};
    for (int i = 0; i < m; ++i)
        cyc.a[i][i] = ans.a[i][i] = 1;
    for (int t = 0; t < p; ++t)
    {
        for (int i = 0; i < m; ++i)
            for (int c = 0; c < 2; ++c)
                if ((a[t] >> c & 1) && go[i][c] < m)
                    step[t].a[i][go[i][c]]++;
        cyc = mul(cyc, step[t]);
    }
    long long q = n / p;
    while (q)
    {
        if (q & 1)
            ans = mul(ans, cyc);
        cyc = mul(cyc, cyc);
        q >>= 1;
    }
    for (int i = 0; i < n % p; ++i)
        ans = mul(ans, step[i]);
    long long sum = 0;
    for (int i = 0; i < m; ++i)
        sum = (sum + ans.a[0][i]) % mod;
    cout << sum << '\n';
}
