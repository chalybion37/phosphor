#pragma once
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("O3")
#endif
namespace scale048reference {
inline void scaleEffects(const juce::Image&source,juce::Image&dest){juce::Image::BitmapData a(source,juce::Image::BitmapData::readOnly),b(dest,juce::Image::BitmapData::writeOnly);if(a.pixelStride!=3||b.pixelStride!=3){juce::Graphics g(dest);g.drawImage(source,dest.getBounds().toFloat());return;}std::vector<int>left(b.width),right(b.width),weights(b.width);for(int x=0;x<b.width;++x){float p=std::max(0.f,(x+.5f)*a.width/b.width-.5f);left[x]=std::min(a.width-1,int(p));right[x]=std::min(a.width-1,left[x]+1);weights[x]=int((p-left[x])*256);}cpurender::rows(b.height,[&](int first,int last){for(int y=first;y<last;++y){float p=std::max(0.f,(y+.5f)*a.height/b.height-.5f);int top=std::min(a.height-1,int(p)),bottom=std::min(a.height-1,top+1),wy=int((p-top)*256);auto*aa=a.getLinePointer(top);auto*bb=a.getLinePointer(bottom);auto*out=b.getLinePointer(y);for(int x=0;x<b.width;++x){int l=left[x]*3,r=right[x]*3,wx=weights[x];for(int c=0;c<3;++c){int v0=aa[l+c]*(256-wx)+aa[r+c]*wx,v1=bb[l+c]*(256-wx)+bb[r+c]*wx;out[x*3+c]=juce::uint8(((v0*(256-wy)+v1*wy)+32768)>>16);}}}});}
}

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
