// 要先抄 mint。op 选择按位与、或、异或中的哪一种，变换和逆变换都按它计算。
enum class BitOp { And, Or, Xor };
void fwt(vector<Mint>& a, BitOp op, bool inv) {
    Mint half = (998244353+1)/2;
    for (int h = 1; h < sz(a); h *= 2)
        for (int i = 0; i < sz(a); i += 2*h) for (int j = i; j < i+h; j++) {
            Mint x = a[j], y = a[j+h];
            if (op == BitOp::Or) a[j+h] = inv ? y-x : y+x;
            if (op == BitOp::And) a[j] = inv ? x-y : x+y;
            if (op == BitOp::Xor) {
                a[j] = x+y; a[j+h] = x-y;
                if (inv) { a[j] *= half; a[j+h] *= half; }
            }
        }
}
vector<Mint> bitProduct(vector<Mint> a, vector<Mint> b, BitOp op) {
    fwt(a,op,false); fwt(b,op,false);
    for (int i = 0; i < sz(a); i++) a[i] *= b[i];
    fwt(a,op,true); return a;
}
