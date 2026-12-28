// hbBackground() for hosts, whose windows have any size (see hbpublic.h): included once by
// HandBookcase and once by WikipediaSearch, whose pages have the same stripes.

QPixmap hbBackground(const QString &name, int w, int h)
{
    QPixmap pix = hbLoadPixmap(name);
    if ((w == pix.width() && h == pix.height()) || pix.isNull())
        return pix;
    const QImage from = pix.convertToImage().convertDepth(32);
    // All the pages have the same stripes, which repeat after 101 pixels; this picture has
    // nothing else at the right.
    const QImage stripes = hbLoadPixmap(QString("background")).convertToImage().convertDepth(32);
    const int left = (w - from.width()) / 2;
    QImage to(w, h, 32);
    for (int y = 0; y < h; y++) {
        const QRgb *f = (const QRgb *)from.scanLine(QMIN(y, from.height() - 1));
        const QRgb *s = (const QRgb *)stripes.scanLine(QMIN(y, stripes.height() - 1));
        QRgb *t = (QRgb *)to.scanLine(y);
        for (int x = 0; x < w; x++) {
            const int i = x - left;
            t[x] = i >= 0 && i < from.width() ? f[i] : s[219 + ((i - 219) % 101 + 101) % 101];
        }
    }
    pix.convertFromImage(to);
    return pix;
}
