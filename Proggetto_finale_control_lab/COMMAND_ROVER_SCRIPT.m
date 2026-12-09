%% Step 5: connessione al rover (timeout breve, così Ctrl+C risponde)
t  = tcpclient('10.21.165.215', 25000, 'Timeout', 2);
t.ByteOrder = 'little-endian';
t1 = tcpclient('10.21.165.215', 25001, 'Timeout', 2);
t1.ByteOrder = 'little-endian';

% Qualunque sia il modo in cui lo script termina (errore, Ctrl+C, fine),
% manda lo stop al rover
stopper = onCleanup(@() stopRover(t));

%% Step 6: avanza fino al target, poi abbassa il forklift
% Parametri
margin     = 4;     % cm di sicurezza dai bordi dell'arena
tol        = 1.5;   % cm di tolleranza sul target
nWrites    = 5;     % comandi per iterazione (meno = meno coda sul rover)
maxTime    = 30;    % s, timeout totale
maxLost    = 3;     % rilevamenti falliti consecutivi prima di fermarsi

% Il target non deve uscire dall'arena
desiredY = min(max(desiredY, margin), arenaHeight - margin);
dirY = sign(desiredY - cmRoverInitial(2));
if dirY == 0, dirY = 1; end

% Finestra con bottone STOP
setappdata(0,'stopRover',false);
fig = figure('Name','STOP','NumberTitle','off','MenuBar','none', ...
    'Position',[100 100 220 100]);
uicontrol(fig,'Style','pushbutton','String','STOP','FontSize',20, ...
    'Units','normalized','Position',[0.05 0.1 0.9 0.8], ...
    'Callback',@(~,~) setappdata(0,'stopRover',true));

reached = false;
lost    = 0;
tStart  = tic;

while toc(tStart) < maxTime
    drawnow;                                  % processa il bottone STOP
    if getappdata(0,'stopRover')
        disp('STOP manuale'); break
    end

    % Un solo write vettoriale invece di 100 chiamate
    write(t, ones(1,nWrites), 'double');

    % Scarta il frame vecchio nel buffer, poi prendi quello attuale
    snapshot(cam);
    im = snapshot(cam);

    try
        orthoViewRover = im2orthoview(im, tform, outputView, outputSize);
        [discCenterX, discCenterY, headingCurrent] = roverPosAng(orthoViewRover, P);
        [x, y] = getLocation(discCenterX, discCenterY, newCorners, ...
            horzOffsetRange, verticalOffsetRange, arenaHeight, cmsPerPx);
        if any(isnan([x y])), error('NaN'); end
        lost = 0;
    catch
        lost = lost + 1;
        fprintf('Rover non rilevato (%d/%d)\n', lost, maxLost);
        if lost >= maxLost, disp('Rover perso: STOP'); break, end
        continue
    end

    fprintf('X = %.1f  Y = %.1f cm\n', x, y);


    % Target raggiunto o superato (nella direzione di marcia)
    if dirY*(desiredY - y) <= tol
        reached = true; break
    end
end

% Stop SEMPRE, prima di qualsiasi altra cosa
stopRover(t);

if reached
    for angle = 180:-1:0
        write(t1, angle, 'double');
        pause(0.005);                         % evita di accodare 181 comandi di colpo
    end
elseif toc(tStart) >= maxTime
    disp('Timeout: target non raggiunto');
end
if isvalid(fig), close(fig); end

%% Funzione locale (in fondo al file)
function stopRover(t)
    try
        write(t, zeros(1,10), 'double');
    catch
    end
end