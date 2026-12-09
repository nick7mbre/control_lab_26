function [x,y,heading] = roverPosAng(IMG,P)
delta = 40;                       % più tollerante
s = strel('disk',2);              % meno aggressivo
IMG = double(IMG);

R_ = IMG(:,:,1); G_ = IMG(:,:,2); B_ = IMG(:,:,3);

Rin = R_ > P(1,1)-delta & G_ < P(1,2)+delta & B_ < P(1,3)+delta;
Gin = R_ < P(2,1)+delta & G_ > P(2,2)-delta & B_ < P(2,3)+delta;
Bin = R_ < P(3,1)+delta & G_ < P(3,2)+delta & B_ > P(3,3)-delta;

cR = largestCentroid(Rin,s,'rosso');
cG = largestCentroid(Gin,s,'verde');
cB = largestCentroid(Bin,s,'blu');

cPlate = (cR + cG + cB)/3;

thetaFinal = atan2d(cPlate(2)-cR(2), cPlate(1)-cR(1)) + 180;
heading = mod(thetaFinal,360);
x = cPlate(1); y = cPlate(2);
end

function c = largestCentroid(mask,s,name)
mask = imclose(imopen(mask,s),s);
st = regionprops(mask,'Centroid','Area');
if isempty(st)
    figure; imshow(mask); title(['Maschera ' name ' vuota']);
    error('Marker %s non trovato: controlla luce/calibrazione P.',name);
end
[~,i] = max([st.Area]);
c = st(i).Centroid;
end