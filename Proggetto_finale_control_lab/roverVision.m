function [cmPlate, heading] = roverVision()
persistent S lastPlate lastHeading n cam

if isempty(S)
    S = load('color.mat');
    cam = webcam('Iriun Webcam');
    files = {'orthoCalibrationData.mat','offsetCalibrationRover.mat'};
    for k = 1:numel(files)
        D = load(files{k});
        for f = fieldnames(D)'
            S.(f{1}) = D.(f{1});
        end
    end
    S.arenaHeight = 50;
    arenaWidth = 70;
    S.cmsPerPx = [arenaWidth    / (max(S.newCorners(:,1)) - min(S.newCorners(:,1))), ...
                  S.arenaHeight / (max(S.newCorners(:,2)) - min(S.newCorners(:,2)))];
    lastPlate = [0 0];
    lastHeading = 0;
    n = 0;
end

cmPlate = lastPlate;
heading = lastHeading;

n = n + 1;
if n <= 3          % fotogrammi di riscaldamento della camera
    return
end

im = snapshot(cam);  % stesso formato di snapshot

if n == 31          % salva un fotogramma per il test
    save('frameSimulink.mat','im');
end

try
    top = im2orthoview(im, S.tform, S.outputView, S.outputSize);
    [x, y, h] = roverPosAng(top, S.P);
    [cx, cy] = getLocation(x, y, S.newCorners, S.horzOffsetRange, ...
        S.verticalOffsetRange, S.arenaHeight, S.cmsPerPx);
    lastPlate = double([cx cy]);
    lastHeading = double(h);
    cmPlate = lastPlate;
    heading = lastHeading;
catch err
    fprintf('Fotogramma %d: %s\n', n, err.message);
end
end