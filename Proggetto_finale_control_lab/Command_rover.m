
%% Pulizia

clc;    % chiude anche webcam e connessioni del run precedente
load color.mat;
load orthoCalibrationData.mat;
load offsetCalibrationRover.mat;

%% Dimensioni Arena

arenaHeight= 42;
arenaWidth = 59.4;

% Calculate the conversion factor to change between pixels and centimeters
arenaWidthPx = max(newCorners(:,1)) - min(newCorners(:,1));
arenaHeightPx = max(newCorners(:,2)) - min(newCorners(:,2));
cmsPerPxHeight = arenaHeight/arenaHeightPx;
cmsPerPxWidth = arenaWidth/arenaWidthPx;

% Package the scaling factors into a vector
cmsPerPx = [cmsPerPxWidth, cmsPerPxHeight];


%% Initialize the webcam
cam = webcam('Iriun Webcam');
preview(cam);
response = input('Once you can see the entire arena and the rover in the preview, please enter "yes": \n','s');
if ~strcmpi(response,'yes')
    while ~strcmpi(response,'yes')
        response = input('Once you can see the entire arena and the rover in the preview, please enter "yes": \n','s');
        clc;
    end
end
closePreview(cam);



%% Take a snapshot
im = snapshot(cam);

% Translate the image to the orthogonal view (Top View)
orthoViewRover = im2orthoview(im,tform,outputView, outputSize);

% Determine the coordinates for the center of the colored disk without corrections
% and the rover's heading (its orientation)
[discCenterX, discCenterY, heading] = roverPosAng_our(orthoViewRover,P);

% Determine the coordinates of the rover's center while incorporating offset values in cm's
[cmRoverInitial(1), cmRoverInitial(2)] = getLocation(discCenterX, discCenterY, newCorners,...
    horzOffsetRange, verticalOffsetRange, arenaHeight, cmsPerPx);

desiredX = cmRoverInitial(2)+20;


%% Collegamento al fottuto arduino
%t  = tcpclient('10.217.43.215', 25000, 'Timeout', 10);
%t.ByteOrder = 'little-endian';   % note the hyphen

%t1 = tcpclient('10.217.43.215', 25001, 'Timeout', 10);
%t1.ByteOrder = 'little-endian';


%% Movimento
if desiredX > arenaWidth
    error('desiredX = %.1f cm è fuori arena: sposta il rover.', desiredX);
end

timeout = 20;    % secondi, da adattare
reached = false;
timer = tic;

while ~reached && toc(timer) < timeout
    write(t, 1, 'double');      % avanti
    pause(0.05);

    im = snapshot(cam);
    orthoViewRover = im2orthoview(im, tform, outputView, outputSize);
    [discCenterX, discCenterY, headingCurrent] = roverPosAng(orthoViewRover, P);
    [cmRoverCurrent(1), cmRoverCurrent(2)] = getLocation(discCenterX, discCenterY, newCorners,...
        horzOffsetRange, verticalOffsetRange, arenaHeight, cmsPerPx);

    fprintf('Y attuale: %.1f cm (target %.1f)\n', cmRoverCurrent(2), desiredX);

    reached = cmRoverCurrent(2) >= desiredX - 1;   % funziona anche se supera il target
end

write(t, 0, 'double');          % STOP, sempre

if reached
    for angle = 180:-1:0        % abbassa il forklift gradualmente
        write(t1, angle, 'double');
        pause(0.02);
    end
else
    warning('Timeout: target non raggiunto.');
end

clear t t1 cam


