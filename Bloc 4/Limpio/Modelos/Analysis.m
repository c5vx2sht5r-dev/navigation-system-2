clear all; clc;

%Change to the working directory using cd

s = tf('s')
K = 3.2
T = 40e-3
Gzetadot = K / (T*s+1)

Tpwm = 2e-3; % Arduino PWM frequency 490 Hz (comprobar con el osciloscopio)
Gpwm = (1 - s*Tpwm/2) / (1 + s*Tpwm/2); % Padé aprox delay
Gzeta = 1/s;

GmotorVel = Gpwm * Gzetadot 
GmotorVelsimp = Gzetadot 
step (GmotorVel)
hold on
step (GmotorVelsimp)

% Comparamos visualmente

% Pasamos a posición
GmotorPos = Gpwm * Gzetadot * Gzeta
GmotorPossimp = Gzetadot * Gzeta
figure
step (GmotorPos)
hold on
step (GmotorPossimp)


% zpk(G) damp(G) pzmap(G)

% sisotool 
% ---- sisotool(GmotorPos)
C = 20.263 * (1 + 0.033*s) % parallel P=20.263 D=0.668679

Ts = 1e-3; % 1e-3 -
Cz = c2d(C, Ts, 'tustin'); % Num Cz [1358 -1317] 1ms ---- --- [688.9 -648.4] 2ms

%sisotool
% ---- sisotool(GmotorPossimp);
Csimp = 16.319 * (1 + 0.025*s) % parallel P=16.319 D=0.407975 - 
Czsimp = c2d(Csimp, Ts, 'tustin'); % Num CZsimp [832.3 -799.6] 1ms  ----- ---- [424.3 -391.7]

Ts = 1e-3
dGmotorPos = c2d(GmotorPos, Ts, 'zoh')
sisotool(dGmotorPos)

% --- OJO Menu STORE y caja lateral para pasar de frecuencia W a Z

z=tf('z', Ts)
Cdig = 372.31 * (z-0.9586) % 372.3 z - 356.9 [372.3 -356.9] = 372.3 - 356.9z-1; 

% OJO ---- Delay form (control / implementation form)

% %u(k) = Kp*e(k) + Kd*(e(k) - e(k-1)) = (Kp+Kd)*e(k) - Kd*e(k-1)
% P = (Kp+Kd) = 372.3 - 356.9 = 15.400
% D = Kd/Ts = 356.9/1000 = 0.3569 -------------- OJO Independent Form


Ts = 1e-3
dGmotorPossimp = c2d(GmotorPossimp, Ts, 'zoh')
sisotool(dGmotorPossimp)

% 539.83 * (z-0.9472) = 539.8 z - 511.3
% P = (Kp+Kd) = 539.8 - 511.3 = 28.5000
% D = Kd/Ts = 511.3/1000 = 0.5113-------------- OJO Independent Form