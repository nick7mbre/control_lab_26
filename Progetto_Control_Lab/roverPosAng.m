function [x,y,heading] = roverPosAng(IMG,P)
% Rileva i tre marker del rover e calcola centro e orientamento.
delta = 20;
disk = strel('disk',3);
P = double(P);

threshR = P(1,:) + delta*[-1  1  1];
threshG = P(2,:) + delta*[ 1 -1  1];
threshB = P(3,:) + delta*[ 1  1 -1];

red   = double(IMG(:,:,1));
green = double(IMG(:,:,2));
blue  = double(IMG(:,:,3));

maskR = red > threshR(1) & green < threshR(2) & blue < threshR(3);
maskG = red < threshG(1) & green > threshG(2) & blue < threshG(3);
maskB = red < threshB(1) & green < threshB(2) & blue > threshB(3);

cR = markerCentroid(maskR,disk);
cG = markerCentroid(maskG,disk);
cB = markerCentroid(maskB,disk);

x = NaN;
y = NaN;
heading = NaN;

if any(~isfinite([cR cG cB]))
    return
end

cPlate = (cR + cG + cB)/3;
d = cPlate - cR;

if hypot(d(1),d(2)) < 1
    return
end

x = cPlate(1);
y = cPlate(2);
heading = mod(atan2d(d(2),d(1)),360);
end

function center = markerCentroid(mask,disk)
mask = imclose(imopen(mask,disk),disk);
regions = regionprops(mask,'Area','Centroid');

center = [NaN NaN];
if ~isempty(regions)
    [~,idx] = max([regions.Area]);
    center = regions(idx).Centroid;
end
end