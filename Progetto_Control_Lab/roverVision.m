function [cmPlate, heading] = roverVision()
% Localizzazione da webcam con acquisizioni distanziate di almeno 0.10 s.
persistent S cam lastPlate lastHeading lastUpdate misure posti
if isempty(S)
    settings = load('color.mat');
    files = {'orthoCalibrationData.mat','offsetCalibrationRover.mat'};
    for k = 1:numel(files)
        data = load(files{k});
        names = fieldnames(data);
        for j = 1:numel(names)
            settings.(names{j}) = data.(names{j});
        end
    end
    settings.arenaHeight = 50;
    arenaWidth = 70;
    widthPx = max(settings.newCorners(:,1)) - min(settings.newCorners(:,1));
    heightPx = max(settings.newCorners(:,2)) - min(settings.newCorners(:,2));
    settings.cmsPerPx = [arenaWidth/widthPx, settings.arenaHeight/heightPx];
    cam = webcam('Iriun Webcam');
    lastPlate = [NaN NaN];
    lastHeading = NaN;
    lastUpdate = [];
    S = settings;
end
% Fra due acquisizioni restituisci l'esito dell'ultimo fotogramma.
cmPlate = lastPlate;
heading = lastHeading;
% NUOVO: durante un colpetto di Missione salta la foto, cosi' il passo dura poco
if isequal(getappdata(0,'roverColpetto'), true)
    return
end
if ~isempty(lastUpdate) && toc(lastUpdate) < 0.10
    return
end
lastUpdate = tic;
% Una nuova acquisizione fallita invalida la posa precedente.
lastPlate = [NaN NaN];
lastHeading = NaN;
try
    frame = snapshot(cam);
    top = im2orthoview(frame,S.tform,S.outputView,S.outputSize);
    % NUOVO: se Missione lo chiede, misura come e' girato il cubo (5 foto)
    tgt = getappdata(0,'roverCercaCubo');
    if numel(tgt) == 2
        [a,pc] = angoloCubo(top,S,tgt, isempty(misure));
        if ~isfinite(a)   % non era vicino a dove diceva la localizzazione: cercalo li' attorno
            seme = macchiaScura(top,S,tgt);
            if all(isfinite(seme))
                [a,pc] = angoloCubo(top,S,seme, isempty(misure));
            end
        end
        if isfinite(a)
            misure(end+1) = a;
            posti(end+1,:) = pc;
        end
        if numel(misure) >= 5
            z = exp(1i*4*misure*pi/180);
            if abs(mean(z)) > 0.8
                setappdata(0,'roverPosCubo', median(posti,1));
                setappdata(0,'roverAngCubo', mod(angle(mean(z))*45/pi, 90));
                setappdata(0,'roverCercaCubo',[]);
            end
            misure = []; posti = zeros(0,2);
        end
    else
        misure = []; posti = zeros(0,2);
    end
    [x,y,h] = roverPosAng(top,S.P);
    if all(isfinite([x y h]))
        [cx,cy] = getLocation(x,y,S.newCorners,S.horzOffsetRange, ...
            S.verticalOffsetRange,S.arenaHeight,S.cmsPerPx);
        if all(isfinite([cx cy]))
            lastPlate = double([cx cy]);
            lastHeading = double(h);
        end
    end
catch err
    fprintf(2,'roverVision: %s\n',err.message);
end
cmPlate = lastPlate;
heading = lastHeading;
end

function [a,pos] = angoloCubo(top,S,tgt,salva)
% Orientamento (0-90 gradi, nel riferimento in cm) del cubo scuro vicino a tgt.
a = NaN; pos = [NaN NaN];
lato = 5.5;   % [cm] lato del cubo
g = mean(double(top),3);
[H,W] = size(g);
% conversione pixel -> cm, ricavata da getLocation
c0 = [W/2 H/2]; d = min(H,W)/4;
[x0,y0] = loc(c0(1),c0(2),S);
[x1,y1] = loc(c0(1)+d,c0(2),S);
[x2,y2] = loc(c0(1),c0(2)+d,S);
J = [x1-x0 x2-x0; y1-y0 y2-y0]/d;
[C,R] = meshgrid(1:W,1:H);
X = x0 + J(1,1)*(C-c0(1)) + J(1,2)*(R-c0(2));
Y = y0 + J(2,1)*(C-c0(1)) + J(2,2)*(R-c0(2));
vicino = hypot(X-tgt(1),Y-tgt(2)) < 10;
if ~any(vicino(:)), return, end
v = sort(g(vicino));
carta = v(max(1,round(0.85*numel(v))));
scuro = g < 0.45*carta;
cx = tgt(1); cy = tgt(2);
for k = 1:6   % si centra sul cubo
    m = scuro & hypot(X-cx,Y-cy) < 0.95*lato;
    if ~any(m(:)), return, end
    cx = mean(X(m)); cy = mean(Y(m));
end
area = nnz(m)*abs(det(J));
if area < 0.4*lato^2 || area > 2.2*lato^2, return, end
z = (X(m)-cx) + 1i*(Y(m)-cy);
m4 = sum(z.^4);
if abs(m4)/sum(abs(z).^4) < 0.03, return, end
a = mod(angle(m4)*45/pi + 45, 90);   % gli spigoli sporgono: la faccia e' a 45 gradi da loro
% posizione: getLocation corregge per l'altezza del piatto del rover, il cubo e' piu' basso
px0 = c0' + J\([cx;cy]-[x0;y0]);
piano = [(px0(1)-min(S.newCorners(:,1)))*S.cmsPerPx(1), ...
         S.arenaHeight-(px0(2)-min(S.newCorners(:,2)))*S.cmsPerPx(2)];
pos = [cx cy];
if norm(piano-pos) < 8
    pos = pos + 0.65*(piano-pos);
end
if salva
    try   % foto di controllo: in rosso come ha capito che e' girato
        img = repmat(uint8(g),[1 1 3]);
        for q = 0:3
            for t = linspace(0,lato,120)
                p = [cx;cy] + t*[cosd(a+90*q); sind(a+90*q)];
                px = round(c0' + J\(p-[x0;y0]));
                if px(1)>=1 && px(1)<=W && px(2)>=1 && px(2)<=H
                    img(px(2),px(1),:) = reshape(uint8([255 0 0]),1,1,3);
                end
            end
        end
        imwrite(img,'cubo_visto.png');
    catch
    end
end
end

function p = macchiaScura(top,S,tgt)
% Il punto con piu' scuro in un quadrato grande come il cubo, entro 25 cm da tgt.
p = [NaN NaN];
g = mean(double(top),3);
[H,W] = size(g);
c0 = [W/2 H/2]; d = min(H,W)/4;
[x0,y0] = loc(c0(1),c0(2),S);
[x1,y1] = loc(c0(1)+d,c0(2),S);
[x2,y2] = loc(c0(1),c0(2)+d,S);
J = [x1-x0 x2-x0; y1-y0 y2-y0]/d;
[C,R] = meshgrid(1:W,1:H);
X = x0 + J(1,1)*(C-c0(1)) + J(1,2)*(R-c0(2));
Y = y0 + J(2,1)*(C-c0(1)) + J(2,2)*(R-c0(2));
vicino = hypot(X-tgt(1),Y-tgt(2)) < 25 & X > 0 & X < 70 & Y > 0 & Y < 50;
if ~any(vicino(:)), return, end
v = sort(g(vicino));
carta = v(max(1,round(0.85*numel(v))));
scuro = double(g < 0.45*carta & vicino);
k = max(3, round(5.5/sqrt(abs(det(J)))));
q = conv2(ones(k,1)/k, ones(1,k)/k, scuro, 'same');
[m,i] = max(q(:));
if m > 0.5
    p = [X(i) Y(i)];
end
end

function [cx,cy] = loc(x,y,S)
[cx,cy] = getLocation(x,y,S.newCorners,S.horzOffsetRange, ...
    S.verticalOffsetRange,S.arenaHeight,S.cmsPerPx);
end