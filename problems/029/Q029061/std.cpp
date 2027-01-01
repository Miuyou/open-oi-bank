#include <bits/stdc++.h>
using namespace std;
const int B = 30;
const int N = (100000 + 1) * B + 5;
int tr[N][2], cnt[N], fst[N], lst[N], tot;
struct Answer
{
    int val, l, r;
    long long num;
};
void insert(int x, int i)
{
    int p = 0;
    for (int k = B - 1; k >= 0; --k)
    {
        int c = x >> k & 1;
        if (!tr[p][c])
            tr[p][c] = ++tot;
        p = tr[p][c];
    }
    if (!cnt[p])
        fst[p] = i;
    lst[p] = i;
    ++cnt[p];
}
void query(int x, int r, bool high, Answer &ans)
{
    int p = 0, v = 0;
    for (int k = B - 1; k >= 0; --k)
    {
        int c = x >> k & 1;
        int b = c ^ high;
        if (!tr[p][b])
            b ^= 1;
        v |= (c ^ b) << k;
        p = tr[p][b];
    }
    int l = (high ? lst[p] : fst[p]) + 1;
    if (high ? v > ans.val : v < ans.val)
    {
        ans = {v, l, r, cnt[p]};
        return;
    }
    if (v != ans.val)
        return;
    ans.num += cnt[p];
    if (high ? r - l < ans.r - ans.l : r - l > ans.r - ans.l)
    {
        ans.l = l;
        ans.r = r;
    }
}
int main()
{
    int n, s = 0;
    cin >> n;
    Answer low = {1 << B, 0, 0, 0}, high = {-1, 0, 0, 0};
    insert(0, 0);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s ^= x;
        query(s, i, false, low);
        query(s, i, true, high);
        insert(s, i);
    }
    cout << low.val << " " << low.num << " " << low.l << " " << low.r << "\n";
    cout << high.val << " " << high.num << " " << high.l << " " << high.r << "\n";
}
