#pragma once
namespace gpudevice {
inline const char*quadVertex130=R"GLSL(#version 130
in vec2 position;out vec2 uv;void main(){uv=position*.5+.5;gl_Position=vec4(position,0.,1.);}
)GLSL";
inline const char*downsampleShader=R"GLSL(#version 120
uniform sampler2D source;uniform vec2 sourceSize,targetSize;varying vec2 uv;
void main(){vec2 p=floor(uv*targetSize),lo=floor(p*sourceSize/targetSize),hi=max(lo+1.,floor((p+1.)*sourceSize/targetSize));vec4 sum=vec4(0.);for(float y=lo.y;y<hi.y;y+=1.)for(float x=lo.x;x<hi.x;x+=1.)sum+=texture2D(source,(vec2(x,y)+.5)/sourceSize);gl_FragColor=sum/((hi.x-lo.x)*(hi.y-lo.y));}
)GLSL";
inline const char*glamourShader=R"GLSL(#version 120
uniform sampler2D source,blur;uniform vec3 settings;varying vec2 uv;
void main(){vec3 original=texture2D(source,uv).rgb,b=texture2D(blur,uv).rgb*vec3(1.+settings.z*.15,1.+settings.z*.02,1.-settings.z*.12);vec3 base=original*(1.-settings.x*.6)+b*settings.x*.6,halo=max(vec3(0.),b-.03)*settings.y*settings.x*1.6;gl_FragColor=vec4(clamp(1.-(1.-base)*(1.-min(vec3(1.),halo)),0.,1.),1.);}
)GLSL";
inline const char*historyShader=R"GLSL(#version 120
uniform sampler2D source,previous;uniform vec2 size;uniform vec4 motion;varying vec2 uv;
void main(){vec2 p=(uv*size-.5-size*.5)/motion.z;vec2 q=vec2(motion.x*p.x-motion.y*p.y,motion.y*p.x+motion.x*p.y)+size*.5;vec3 old=vec3(0.);if(q.x>=0.&&q.y>=0.&&q.x<size.x-1.&&q.y<size.y-1.)old=texture2D(previous,(q+.5)/size).rgb;vec3 core=texture2D(source,uv).rgb;gl_FragColor=vec4(clamp(core+old*motion.w*(1.-clamp(core,0.,1.)),0.,1.),1.);}
)GLSL";
inline const char*feedbackShader=R"GLSL(#version 120
uniform sampler2D source,previous;uniform vec2 size,drift;uniform vec4 motion,flow,colourControls,mixControls;uniform vec3 hue0,hue1,hue2;uniform int edges,mirror,hold;varying vec2 uv;
vec3 old(vec2 p){if(edges==1)p=mod(p,size);else if(edges==2){vec2 period=2.*(size-1.);p=mod(p,period);p=min(p,period-p);}if(p.x<0.||p.y<0.||p.x>size.x-1.||p.y>size.y-1.)return vec3(0.);vec2 a=floor(p),f=p-a,b=min(size-1.,a+1.);if(edges==1)b=mod(a+1.,size);return mix(mix(texture2D(previous,(a+.5)/size).rgb,texture2D(previous,(vec2(b.x,a.y)+.5)/size).rgb,f.x),mix(texture2D(previous,(vec2(a.x,b.y)+.5)/size).rgb,texture2D(previous,(b+.5)/size).rgb,f.x),f.y);}
void main(){float shortSide=min(size.x,size.y);vec2 p=(floor(uv*size)-size*.5)/shortSide;float angle=motion.y+flow.w*length(p),ca=cos(angle),sa=sin(angle);p=vec2(p.x*ca-p.y*sa,p.x*sa+p.y*ca)/motion.x;
if(motion.w>0.&&mirror==1)p.x=abs(p.x);else if(motion.w>0.&&mirror>=2){float sectors=mirror==2?4.:mirror==3?6.:8.,sector=6.283185307/sectors,a=atan(p.y,p.x);a=abs(mod(a+6.283185307+sector*.5,sector)-sector*.5);p=vec2(cos(a),sin(a))*length(p);}
float t=flow.x,f=flow.y;vec2 warp=vec2(sin(p.y*f+t*.67)+.4*sin((p.x+p.y)*f*.61-t*.37),cos(p.x*f-t*.53)+.4*cos((p.x-p.y)*f*.73+t*.29))*flow.z;
vec2 q=size*.5+(p+warp)*shortSide-drift;float chroma=colourControls.x;vec3 echo=vec3(old(q-vec2(chroma,0.)).r,old(q).g,old(q+vec2(chroma,0.)).b),c=max(vec3(0.),vec3(dot(hue0,echo),dot(hue1,echo),dot(hue2,echo))*motion.z);float peak=max(c.r,max(c.g,c.b));float injection=hold!=0||motion.w<=0.?0.:mixControls.y*min(motion.w,3.)*(1.-min(1.,peak)*.8);vec3 inputColour=texture2D(source,uv).rgb;c+=inputColour*injection;float pedestal=min(c.r,min(c.g,c.b))*(hold!=0?0.:(.04+colourControls.y*.12))*min(motion.w,1.);c=max(vec3(0.),c-pedestal);c=clamp(c/max(1.,max(c.r,max(c.g,c.b))),0.,1.);gl_FragData[0]=vec4(c,1.);vec3 display=pow(c,vec3(.85+colourControls.y*.5));gl_FragData[1]=vec4(clamp(mix(inputColour,display,hold!=0?1.:mixControls.x),0.,1.),1.);}
)GLSL";
inline const char*postShader=R"GLSL(#version 130
uniform sampler2D history,core,glow;uniform vec2 size;uniform vec4 tone;uniform vec4 colourSettings;uniform vec4 effects;uniform float vignette,time;
in vec2 uv;out vec4 result;
vec3 at(vec2 p){return p.x<0.||p.y<0.||p.x>=size.x-1.||p.y>=size.y-1.?vec3(0.):texture(history,(p+.5)/size).rgb;}
vec3 hueRGB(float h){return clamp(abs(fract(h+vec3(0.,2./3.,1./3.))*6.-3.)-1.,0.,1.);}
void main(){vec2 p=floor(uv*size);vec3 raw=texture(history,uv).rgb-clamp(texture(core,uv).rgb,0.,1.);if(effects.x>0.)raw+=texture(glow,uv).rgb*effects.x;float ir=max(2.,floor(size.x/90.)),br=max(2.,floor(size.x/180.));if(effects.y>0.)raw+=(at(p+vec2(ir,0.))+at(p-vec2(ir,0.))+at(p+vec2(0.,ir))+at(p-vec2(0.,ir)))*effects.y;if(effects.z>0.)raw+=max(vec3(0.),(at(p+vec2(br,br))+at(p+vec2(-br,br))+at(p+vec2(br,-br))+at(p-vec2(br,br)))*.25-.25)*effects.z;
float noise=0.;if(effects.w>0.){uint h=uint(p.x)*374761393u+uint(p.y)*668265263u+uint(time*30.)*1274126177u;h=(h^(h>>13))*1274126177u;noise=(float(h&65535u)/65535.-.5)*effects.w*.12;}vec2 d=(p-size*.5)/size;raw=max(vec3(0.),(raw+noise)*(1.-vignette*min(1.,dot(d,d)*2.)));float hi=max(raw.r,max(raw.g,raw.b)),lo=min(raw.r,min(raw.g,raw.b)),delta=hi-lo;if(hi<=0.){result=vec4(0.,0.,0.,1.);return;}float hue=colourSettings.x;if(delta>.00001){if(hi==raw.r)hue=(raw.g-raw.b)/delta/6.;else if(hi==raw.g)hue=((raw.b-raw.r)/delta+2.)/6.;else hue=((raw.r-raw.g)/delta+4.)/6.;}float offset=hue-colourSettings.x;offset-=floor(offset+.5);hue=fract(colourSettings.x+offset*colourSettings.y);float sat=(hi>.00001?delta/hi:0.)*colourSettings.z,bright=(1.-exp(-hi*tone.x))*tone.y;result=vec4(clamp(mix(vec3(1.),hueRGB(hue),sat)*bright,0.,1.),1.);}
)GLSL";
inline const char*combineShader=R"GLSL(#version 120
uniform sampler2D effects,ink;uniform vec2 size;uniform vec3 scan;uniform int shadows;varying vec2 uv;
void main(){vec3 a=texture2D(effects,uv).rgb,b=texture2D(ink,uv).rgb;vec3 c=shadows!=0?b:a+(1.-a)*b;float gain=1.;if(scan.x>0.){float scale=max(.001,min(size.x,size.y)/1080.),period=max(.25,scan.y*scale),halfWidth=clamp(scan.z,.05,scan.y*.95)*scale*.5,edge=max(.1,min(.5,halfWidth*.5)),phase=mod(floor(uv.y*size.y),period),distance=min(phase,period-phase),t=clamp((distance-halfWidth+edge)/(2.*edge),0.,1.);gain=1.-scan.x*.22*(1.-t*t*(3.-2.*t));}gl_FragColor=vec4(c*gain,1.);}
)GLSL";
inline const char*screenCombineShader=R"GLSL(#version 120
uniform sampler2D effects,ink,previous;uniform vec2 size;uniform vec3 scan;uniform int shadows;uniform float opacity;varying vec2 uv;
void main(){vec3 a=texture2D(effects,uv).rgb,b=texture2D(ink,uv).rgb;vec3 c=shadows!=0?b:a+(1.-a)*b;float gain=1.;if(scan.x>0.){float scale=max(.001,min(size.x,size.y)/1080.),period=max(.25,scan.y*scale),halfWidth=clamp(scan.z,.05,scan.y*.95)*scale*.5,edge=max(.1,min(.5,halfWidth*.5)),phase=mod(floor(uv.y*size.y),period),distance=min(phase,period-phase),t=clamp((distance-halfWidth+edge)/(2.*edge),0.,1.);gain=1.-scan.x*.22*(1.-t*t*(3.-2.*t));}c=c*gain;gl_FragData[0]=vec4(c,1.);vec3 stored=floor(clamp(c,0.,1.)*255.+.5)/255.;vec3 below=texture2D(previous,uv).rgb;gl_FragData[1]=vec4(clamp(mix(below,1.-(1.-below)*(1.-stored),opacity),0.,1.),1.);}
)GLSL";
inline const char*crtOffShader=R"GLSL(#version 120
uniform sampler2D source;uniform vec2 size;uniform float progress;varying vec2 uv;
void main(){if(progress>=1.){gl_FragColor=vec4(0.,0.,0.,1.);return;}float a=clamp(progress/.62,0.,1.),b=clamp((progress-.62)/.26,0.,1.),shortSide=min(size.x,size.y),sx=max(.003*shortSide/size.x,(1.-b)*(1.-b)),sy=max(.003*shortSide/size.y,(1.-a)*(1.-a)),fade=1.-clamp((progress-.88)/.12,0.,1.),white=clamp((progress-.35)/.27,0.,1.);vec2 p=uv-.5;vec2 mask=clamp((vec2(sx,sy)*.5-abs(p))*size+.5,0.,1.);vec3 c=texture2D(source,clamp((p/vec2(sx,sy)+.5)*size-.5,vec2(0.),size-1.)/size+.5/size).rgb;gl_FragColor=vec4(mix(c,vec3(1.),white)*mask.x*mask.y*fade*fade,1.);}
)GLSL";
// Final surface sampling stays on the GPU. Weighted pixel areas retain native
// detail when a high-resolution scene is displayed in a smaller viewport.
inline const char*presentationShader=R"GLSL(#version 120
uniform sampler2D source;uniform vec2 sourceSize,targetSize;uniform int flip;varying vec2 uv;
void main(){vec2 q=vec2(uv.x,flip!=0?1.-uv.y:uv.y);if(sourceSize.x<=targetSize.x&&sourceSize.y<=targetSize.y){gl_FragColor=vec4(texture2D(source,q).rgb,1.);return;}vec2 p=floor(q*targetSize),lo=p*sourceSize/targetSize,hi=(p+1.)*sourceSize/targetSize;vec3 sum=vec3(0.);float weight=0.;for(float y=floor(lo.y);y<ceil(hi.y);y+=1.)for(float x=floor(lo.x);x<ceil(hi.x);x+=1.){float w=max(0.,min(x+1.,hi.x)-max(x,lo.x))*max(0.,min(y+1.,hi.y)-max(y,lo.y));sum+=texture2D(source,(vec2(x,y)+.5)/sourceSize).rgb*w;weight+=w;}gl_FragColor=vec4(sum/max(.00001,weight),1.);}
)GLSL";
inline const char*spatialShader=R"GLSL(#version 130
uniform sampler2D source;uniform vec2 size;uniform vec4 effects;uniform vec3 aperture;uniform float time;in vec2 uv;out vec4 result;
vec3 at(vec2 p){return p.x<0.||p.y<0.||p.x>size.x-1.||p.y>size.y-1.?vec3(0.):texture(source,(p+.5)/size).rgb;}
void main(){vec2 p=floor(uv*size),q=p;float reference=1080./min(size.x,size.y);uint band=uint(floor(p.y*reference/(effects.x>.5?12.:38.)))*747796405u+uint(time*11.)*2891336453u;band=(band^(band>>16))*2246822519u;if(float(band%100u)<effects.x*35.)q.x+=(float((band>>8)%200u)/100.-1.)*size.x*.15*effects.x;if(effects.z>0.){q.x+=sin(p.y*reference*.013+time)*size.x*.035*effects.z;q.y+=cos(p.x*reference*.017-time)*size.y*.018*effects.z;}if(effects.w>0.)q.x=mix(q.x,size.x*.5+abs(q.x-size.x*.5),effects.w);float shift=effects.y*size.x*.018;vec3 c;if(shift==0.)c=at(q);else c=vec3(at(q-vec2(shift,0.)).r,at(q).g,at(q+vec2(shift,0.)).b);if(aperture.x>0.){float r=length((p-size*.5)/min(size.x,size.y)),t=clamp((r-aperture.y+aperture.z)/aperture.z,0.,1.);c*=1.-aperture.x*t*t*(3.-2.*t);}result=vec4(c,1.);}
)GLSL";
inline const char*compositeShader=R"GLSL(#version 120
uniform sampler2D previous,source;uniform vec2 size;uniform float opacity;uniform int mode,maskMode,alphaMode,gradeOn;uniform vec4 placement,grade0,grade1;uniform vec4 masking;uniform float hueShift;uniform int premultiplied,layoutOn;uniform vec2 rotation;varying vec2 uv;
float smoothValue(float a,float b,float x){float t=clamp((x-a)/max(.00001,b-a),0.,1.);return t*t*(3.-2.*t);}
vec3 hueRGB(float h){return clamp(abs(fract(h+vec3(0.,2./3.,1./3.))*6.-3.)-1.,0.,1.);}
vec3 rotateHue(vec3 c,float shift){float hi=max(c.r,max(c.g,c.b)),lo=min(c.r,min(c.g,c.b)),delta=hi-lo,h=0.;if(delta>.00001){if(hi==c.r)h=(c.g-c.b)/delta/6.;else if(hi==c.g)h=((c.b-c.r)/delta+2.)/6.;else h=((c.r-c.g)/delta+4.)/6.;}float sat=hi>.00001?delta/hi:0.;return mix(vec3(1.),hueRGB(h+shift),sat)*hi;}
void main(){vec3 d=texture2D(previous,uv).rgb;float ca=rotation.x,sa=rotation.y;vec2 sampleUV=uv;if(layoutOn!=0){vec2 p=uv*size-placement.xy*size;sampleUV=(vec2(ca*p.x+sa*p.y,-sa*p.x+ca*p.y)/placement.z+size*.5)/size;}float alpha=opacity;if(sampleUV.x<0.||sampleUV.y<0.||sampleUV.x>1.||sampleUV.y>1.){gl_FragColor=vec4(d,1.);return;}vec4 sampled=texture2D(source,sampleUV);alpha*=sampled.a;vec3 s=premultiplied!=0&&sampled.a>0.?sampled.rgb/sampled.a:sampled.rgb;
if(gradeOn!=0){s=clamp((s-.5)*grade0.y+.5+grade0.x*.5,0.,1.);s+=grade1.x*(1.-s)*(1.-s)*.35+grade1.y*s*s*.35;s=pow(clamp(s,0.,1.),vec3(1./grade0.z));vec3 balance=vec3(grade1.z*.5+grade1.w*.15,-grade1.w*.3,-grade1.z*.5+grade1.w*.15);s=clamp(s*exp2(balance),0.,1.);float l=dot(s,vec3(.2126,.7152,.0722));s=clamp(vec3(l)+(s-l)*grade0.w,0.,1.);}if(abs(hueShift)>.00001)s=rotateHue(s,hueShift);
if(alphaMode==1)alpha*=smoothValue(masking.x,masking.x+masking.y,max(s.r,max(s.g,s.b)));else if(alphaMode==2)alpha*=smoothValue(masking.x,masking.x+masking.y,dot(s,vec3(.2126,.7152,.0722)));
vec2 m=uv*size-.5-placement.xy*size;m=vec2(ca*m.x+sa*m.y,-sa*m.x+ca*m.y)*2./min(size.x,size.y)/placement.z;float radius=.05+masking.z*.95,soft=.002+masking.w*.5;if(maskMode==1)alpha*=1.-smoothValue(radius-soft,radius,length(m));else if(maskMode==2)alpha*=1.-smoothValue(radius-soft,radius,max(abs(m.x),abs(m.y)));else if(maskMode==3)alpha*=dot(d,vec3(.2126,.7152,.0722));else if(maskMode==4)alpha*=1.-dot(d,vec3(.2126,.7152,.0722));
vec3 c=s;if(mode==1)c=min(vec3(1.),d+s);else if(mode==2)c=1.-(1.-d)*(1.-s);else if(mode==3)c=d*s;else if(mode==4)c=abs(d-s);gl_FragColor=vec4(clamp(mix(d,c,alpha),0.,1.),1.);}
)GLSL";
inline const char*pairedPresentationShader=R"GLSL(#version 120
uniform sampler2D source;uniform vec2 sourceSize,targetSize;uniform int flip;varying vec2 uv;
void main(){vec2 q=vec2(uv.x,flip!=0?1.-uv.y:uv.y);if(sourceSize.x<=targetSize.x&&sourceSize.y<=targetSize.y){gl_FragColor=vec4(texture2D(source,q).rgb,1.);return;}vec2 p=floor(q*targetSize),lo=p*sourceSize/targetSize,hi=(p+1.)*sourceSize/targetSize;vec3 sum=vec3(0.);float weight=0.;for(float y=floor(lo.y);y<ceil(hi.y);y+=2.){float a=max(0.,min(y+1.,hi.y)-max(y,lo.y)),b=max(0.,min(y+2.,hi.y)-max(y+1.,lo.y)),wy=a+b,sy=(y+.5+b/wy)/sourceSize.y;for(float x=floor(lo.x);x<ceil(hi.x);x+=2.){float c=max(0.,min(x+1.,hi.x)-max(x,lo.x)),d=max(0.,min(x+2.,hi.x)-max(x+1.,lo.x)),wx=c+d,w=wx*wy;sum+=texture2D(source,vec2((x+.5+d/wx)/sourceSize.x,sy)).rgb*w;weight+=w;}}gl_FragColor=vec4(sum/max(.00001,weight),1.);}
)GLSL";
inline const char*pairedDownsampleShader=R"GLSL(#version 120
uniform sampler2D source;uniform vec2 sourceSize,targetSize;varying vec2 uv;
void main(){vec2 p=floor(uv*targetSize),lo=floor(p*sourceSize/targetSize),hi=max(lo+1.,floor((p+1.)*sourceSize/targetSize));vec4 sum=vec4(0.);for(float y=lo.y;y<hi.y;y+=2.){float wy=min(2.,hi.y-y);for(float x=lo.x;x<hi.x;x+=2.){float wx=min(2.,hi.x-x);sum+=texture2D(source,(vec2(x,y)+vec2(wx,wy)*.5)/sourceSize)*(wx*wy);}}gl_FragColor=sum/((hi.x-lo.x)*(hi.y-lo.y));}
)GLSL";
inline const char*spatialScreenShader=R"GLSL(#version 130
uniform sampler2D source;uniform vec2 size;uniform vec4 effects;uniform vec3 aperture;uniform float time;in vec2 uv;uniform sampler2D previous;uniform float opacity;
vec3 at(vec2 p){return p.x<0.||p.y<0.||p.x>size.x-1.||p.y>size.y-1.?vec3(0.):texture(source,(p+.5)/size).rgb;}
void main(){vec2 p=floor(uv*size),q=p;float reference=1080./min(size.x,size.y);uint band=uint(floor(p.y*reference/(effects.x>.5?12.:38.)))*747796405u+uint(time*11.)*2891336453u;band=(band^(band>>16))*2246822519u;if(float(band%100u)<effects.x*35.)q.x+=(float((band>>8)%200u)/100.-1.)*size.x*.15*effects.x;if(effects.z>0.){q.x+=sin(p.y*reference*.013+time)*size.x*.035*effects.z;q.y+=cos(p.x*reference*.017-time)*size.y*.018*effects.z;}if(effects.w>0.)q.x=mix(q.x,size.x*.5+abs(q.x-size.x*.5),effects.w);float shift=effects.y*size.x*.018;vec3 c;if(shift==0.)c=at(q);else c=vec3(at(q-vec2(shift,0.)).r,at(q).g,at(q+vec2(shift,0.)).b);if(aperture.x>0.){float r=length((p-size*.5)/min(size.x,size.y)),t=clamp((r-aperture.y+aperture.z)/aperture.z,0.,1.);c*=1.-aperture.x*t*t*(3.-2.*t);}gl_FragData[0]=vec4(c,1.);vec3 stored=floor(clamp(c,0.,1.)*255.+.5)/255.;vec3 below=texture(previous,uv).rgb;gl_FragData[1]=vec4(clamp(mix(below,1.-(1.-below)*(1.-stored),opacity),0.,1.),1.);}
)GLSL";

}
