function testCamera
% Mostra cosa vede la webcam. Non invia nessun comando al rover.
clear roverVision

S = load('color.mat');
files = {'orthoCalibrationData.mat','offsetCalibrationRover.mat'};
for k = 1:numel(files)
    d = load(files{k});
    n = fieldnames(d);
    for j = 1:numel(n)
        S.(n{j}) = d.(n{j});
    end
end

cam = webcam('Iriun Webcam');
pause(1.5);
frame = snapshot(cam);
clear cam

top = im2orthoview(frame,S.tform,S.outputView,S.outputSize);
R = double(top(:,:,1)); G = double(top(:,:,2)); B = double(top(:,:,3));
P = double(S.P);
delta = 30;

t = {P(1,:)+delta*[-1 1 1], P(2,:)+delta*[1 -1 1], P(3,:)+delta*[1 1 -1]};
masks = { R > t{1}(1) & G < t{1}(2) & B < t{1}(3), ...
    R < t{2}(1) & G > t{2}(2) & B < t{2}(3), ...
    R < t{3}(1) & G < t{3}(2) & B > t{3}(3) };
nomi = {'ROSSO','VERDE','BLU'};

figure('Name','testCamera','Color','w');
subplot(2,3,1); imshow(frame); title('webcam');
subplot(2,3,2); imshow(top);   title('arena raddrizzata');
fprintf('\n----- testCamera -----\nColori salvati in P:\n');
disp(P);
for i = 1:3
    m = imclose(imopen(masks{i},strel('disk',2)),strel('disk',2));
    r = regionprops(m,'Area');
    if isempty(r)
        msg = 'NON TROVATO';
    else
        msg = sprintf('trovato: %d macchie, la piu'' grande %d px',numel(r),max([r.Area]));
    end
    fprintf('%-6s %s\n',nomi{i},msg);
    subplot(2,3,3+i); imshow(m); title([nomi{i} ' - ' msg]);
end

try
    [x,y,h] = roverPosAng(top,S.P);
    fprintf('roverPosAng: x=%.1f  y=%.1f  heading=%.1f\n',x,y,h);
    if all(isfinite([x y h]))
        widthPx  = max(S.newCorners(:,1)) - min(S.newCorners(:,1));
        heightPx = max(S.newCorners(:,2)) - min(S.newCorners(:,2));
        [cx,cy] = getLocation(x,y,S.newCorners,S.horzOffsetRange, ...
            S.verticalOffsetRange,50,[70/widthPx, 50/heightPx]);
        fprintf('getLocation: x=%.1f cm  y=%.1f cm  -> TUTTO OK\n',cx,cy);
    else
        fprintf('Manca almeno un pallino -> per questo il rover non si muove.\n');
    end
catch e
    fprintf(2,'ERRORE: %s\n',getReport(e));
end
end