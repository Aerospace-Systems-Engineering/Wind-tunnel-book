---
id: index
title: The Wind Tunnel
sidebar_label: The Wind Tunnel
slug: /windtunnel
---

import Quiz from '@site/src/components/Quiz';

# The Wind Tunnel

The PROTOFLOW Wind Tunnel is a closed-circuit wind tunnel with four right-angle turns, three of which are implemented using vaned corners. The fourth turn is provided by the centrifugal fan, which draws air in axially and discharges it radially. The return duct is positioned vertically above the test section rather than alongside it, allowing the circuit to fit within a single vertical plane. The flow circulates clockwise, with the test section and fan located in the lower leg and the air returning to the settling chamber through the upper duct.

![General arrangement of the closed-circuit wind tunnel. The flow circulates clockwise. The numbered stations correspond to the table below.](/img/ProtoFlowSchematic.png)

The key specifications of PROTOFLOW are:

| Quantity | Value |
|----------|-------|
| Test-section cross-section | 500 × 500 mm |
| Test-section length | 1000 mm |
| Maximum test-section velocity | 21 m/s |
| Reynolds number | $Re \approx 1.9\times10^5$ for an airfoil with a chord of 133 mm at 21 m/s |
| Maximum model blockage | 10% of the test-section cross-section (25 000 mm² frontal area) |
| Test-section centerline height | 1.8 m above the floor |

## Wind tunnel components

The table below lists the circuit components in flow order, together with their cross-sectional dimensions and the local velocity and dynamic pressure, normalized by their test-section values. The final two columns show how the expanding cross-sectional areas of the diffusers reduce the flow velocity and dynamic pressure throughout the circuit. In the return duct, the velocity is only one-quarter of its test-section value, corresponding to approximately 6% of the dynamic pressure. The pressure loss of each component is proportional to its loss coefficient and the local dynamic pressure, so the low velocity limits the losses in the return duct, corners, settling chamber, honeycomb, and screens.

| Num | Component | Cross-section [mm] | $V/V_\text{ts}$ | $q/q_\text{ts}$ |
|:---:|-----------|--------------------|-----------------|-----------------|
| 1 | Settling chamber | 1000 × 1000 | 0.25 | 0.06 |
| 2 | Contraction | 1000 × 1000 → 500 × 500 | 0.25 → 1.00 | 0.06 → 1.00 |
| 3 | Test section | 500 × 500 | 1.00 | 1.00 |
| 4 | Diffuser 1 | 500 × 500 → ∅710 | 1.00 → 0.63 | 1.00 → 0.40 |
| 5 | Flexible sleeve | ∅710 | 0.63 | 0.40 |
| 6 | Centrifugal fan | ∅710 → 900 × 437 | 0.63 → 0.64 | 0.40 |
| 7 | Diffuser 2 | 900 × 437 → 701 × 701 | 0.64 → 0.51 | 0.40 → 0.26 |
| 8 | Corner 1 (vaned) | 701 × 701 | 0.51 | 0.26 |
| 9 | Diffuser 3 | 701 × 701 → 1000 × 1000 | 0.51 → 0.25 | 0.26 → 0.06 |
| 10 | Corner 2 (vaned) | 1000 × 1000 | 0.25 | 0.06 |
| 11 | Vertical return duct | 1000 × 1000 | 0.25 | 0.06 |
| 12 | Corner 3 (vaned) | 1000 × 1000 | 0.25 | 0.06 |

The wind tunnel components are detailed below.

### Settling chamber

The settling chamber (station 1) is positioned at the largest cross-section of the circuit, where the low flow velocity favors the effectiveness of the flow-conditioning elements [[Barlow et al., 1999](/references#barlow1999)]. It has a cross-section of 1000 × 1000 mm and contains a honeycomb followed by four screens. The honeycomb suppresses transverse velocity components and residual swirl from the upstream corner by aligning the flow with the duct axis. It is 50 mm deep, with hexagonal cells approximately 5 mm across flats and a wall thickness of 0.15–0.20 mm, giving a length-to-cell-size ratio of approximately 10. The screens further reduce velocity fluctuations. Each screen has a mesh opening of 1.5 mm and a wire diameter of 0.3 mm, corresponding to an open-area ratio of $(1.5/1.8)^2 \approx 0.69$.

### Contraction

The contraction (station 2) accelerates the flow from a 1000 × 1000 mm inlet to a 500 × 500 mm outlet, corresponding to an area contraction ratio of 4.0. In addition to increasing the velocity, this acceleration helps reduce flow non-uniformity and relative turbulence intensity at the outlet.

### Test section

The test section (station 3) has a square cross-section of 500 × 500 mm, matching the contraction outlet, and a length of 1000 mm. The sidewalls are made of transparent polycarbonate (Lexan), allowing direct observation of the model and flow visualizations.

The boundary layers on the walls grow along the test section. Their thickness follows from the turbulent flat-plate approximation [[Anderson, 2017](/references#anderson2017)]:

$$
\delta \approx 0.37 \frac{x}{Re_x^{1/5}},
\qquad
Re_x = \frac{Ux}{\nu},
$$

where $x$ is the distance from the start of the boundary layer, $U$ is the free-stream velocity, and $\nu$ is the kinematic viscosity. For $U = 18$ m/s, $\nu = 1.5 \times 10^{-5}$ m²/s, and $x = 1.0$ m, the boundary layer at the end of the test section is approximately 23 mm thick.

This thickness does not directly represent the resulting flow blockage. The effective reduction in flow area can be estimated using the boundary-layer displacement thickness, which accounts for the reduced velocity within the boundary layer. Assuming a turbulent one-seventh-power velocity profile [[Smits, 2024](/references#smits2024)], the displacement thickness is given by

$$
\delta^* = \int_0^\delta \left(1-\frac{u}{U}\right)dy
= \frac{\delta}{8}
\approx 2.9~\mathrm{mm}.
$$

Assuming equal boundary-layer displacement thicknesses along all four walls, the corresponding reduction in effective cross-sectional area is

$$
\beta_{\mathrm{wall}} =
1-\frac{(H-2\delta^*)^2}{H^2}
\approx 2.3\%,
$$

where $H = 0.5$ m. This estimate assumes that the boundary layer develops from the test-section inlet and does not account for the boundary-layer conditions at the contraction outlet.

### Diffusers

The circuit contains three diffusers (stations 4, 7, and 9) that decelerate the flow between components. Diffuser 1 connects the square test section to the circular fan inlet, Diffuser 2 connects the rectangular fan outlet to the first vaned corner, and Diffuser 3 is the upper return duct.

The geometries of the three diffusers are listed in the table below. The equivalent conical half-angle $\theta_{eq}$ corresponds to a cone with the same length and inlet and outlet areas.

| Diffuser | Station | Inlet [mm] | Outlet [mm] | $AR$ | Length [mm] | $L/H_i$ | $\theta_{eq}$ [°] |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 4 | 500 × 500 | ∅710 | 1.58 | 1250 | 2.50 | 3.34 |
| 2 | 7 | 900 × 437 | 701 × 701 | 1.25 | 860 | 1.37 | 2.78 |
| 3 | 9 | 701 × 701 | 1000 × 1000 | 2.04 | 4400 | 6.28 | 2.20 |

The figure below places the diffusers on the empirical flow-regime map of Kline, Abbott and Fox [[Kline et al., 1959](/references#kline1959)], further investigated by Reneau, Johnston and Kline [[Reneau et al., 1967](/references#reneau1967)]. The map relates the area ratio $AR=A_e/A_i$ to the dimensionless length $L/H_i$, where $L$ is the diffuser length. For the present geometries, an equivalent inlet dimension $H_i=\sqrt{A_i}=\sqrt{ab}$ is used, corresponding to the side length of a square with the same inlet area, where $a$ and $b$ are the inlet dimensions. The red boundary separates the regions of no appreciable stall and unsteady flow, indicating the onset of significant flow separation. All three diffusers lie on or close to this boundary.

<img src={require("@site/static/img/diffuser_stall_chart_REVA02.png").default} alt="Flow-regime map for straight two-dimensional diffusers, showing the three diffusers (stations 4, 7, and 9)." style={{display: "block", width: "100%", maxWidth: "450px", margin: "0 auto"}} />

The applicability of the map is limited by differences between the reference experiments and the present diffuser geometries. The original map was developed for straight two-dimensional diffusers, whereas all three diffusers involve changes in cross-sectional shape. Diffuser 3 expands in both directions, with wall angles of approximately 1.95°, while Diffuser 2 expands in one direction and contracts in the other, resulting in an expanding-wall angle of approximately 8.7°. These differences, together with potentially non-uniform inlet conditions, particularly downstream of the centrifugal fan, affect the risk of flow separation. The map therefore indicates, but does not guarantee, attached flow.

### Corner vanes

The three corners use the SA070.61 guide-vane profile developed by Sahlin and Johansson [[Sahlin & Johansson, 1991](/references#sahlin1991)], shown below with a chord length of $c = 162.6$ mm. The reference vane cascade has a spacing-to-chord ratio of $d/c = 0.61$.

<img src={require("@site/static/img/sa070_61_profile.png").default} alt="SA070.61 corner-vane profile with a chord length of c = 162.6 mm." style={{display: "block", width: "100%", maxWidth: "450px", margin: "0 auto"}} />

Corner 1 (station 8), with a cross-section of 701 × 701 mm, contains eight guide vanes with a chord length of $c = 162.6$ mm. Corners 2 and 3 (stations 10 and 12), both measuring 1000 × 1000 mm, each contain ten vanes with a chord length of $c = 210.7$ mm. Each vane segment is 3D printed in a single piece.

Assuming the vanes are evenly distributed along the corner diagonal, with $N+1$ equal passages, the vane spacing can be estimated as

$$
d = \frac{\sqrt{2}W}{N+1},
$$

where $W$ is the duct width and $N$ is the number of vanes. With eight vanes in Corner 1 and ten vanes in each of Corners 2 and 3, the corresponding spacings are

$$
d_1 = \frac{\sqrt{2}\times701}{8+1} = 110.2~\mathrm{mm},
\qquad
d_{2,3} = \frac{\sqrt{2}\times1000}{10+1} = 128.6~\mathrm{mm}.
$$

These spacings correspond to spacing-to-chord ratios of $d/c = 0.68$ for Corner 1 and $0.61$ for Corners 2 and 3. Corners 2 and 3 thus match the reference ratio, while Corner 1 has a slightly larger spacing. The arrangement of the vanes in Corner 1 (left) and in Corners 2 and 3 (right) is shown below, drawn to the same scale.

<div style={{display: "flex", alignItems: "flex-end", gap: "1rem", maxWidth: "700px", margin: "0 auto"}}>
  <div style={{flex: "1492 1 0", textAlign: "center"}}>
    <img src={require("@site/static/img/Corner_Vane_SA070-61_d_c_REVA15.png").default} alt="Arrangement of eight SA070.61 guide vanes in Corner 1, with a spacing-to-chord ratio of 0.68." style={{width: "100%"}} />
    <div>Corner 1</div>
  </div>
  <div style={{flex: "2129 1 0", textAlign: "center"}}>
    <img src={require("@site/static/img/Corner_Vane_SA070-61_corner23_REVA02.png").default} alt="Arrangement of ten SA070.61 guide vanes in Corners 2 and 3, with a spacing-to-chord ratio of 0.61." style={{width: "100%"}} />
    <div>Corners 2 and 3</div>
  </div>
</div>

### Centrifugal fan

The Ventomatic AEC 710/4D centrifugal fan (station 6) has a 710 mm impeller, directly driven by a four-pole 7.5 kW motor at a nominal speed of 1400 rpm [[Ventomatic, 2024](/references#ventomaticAEC710)]. The fan speed is controlled by an Invertek Optidrive VTC frequency converter. The fan's main specifications are listed in the table below.

The fan is connected to Diffuser 1 through a flexible sleeve (station 5), which limits the transmission of vibrations to the test section and accommodates minor alignment differences between the components.

| Quantity | Value |
|----------|-------|
| Impeller diameter $D_2$ | 710 mm |
| Rotational speed $n$ | 1400 rpm |
| Tip speed $U_2 = \pi D_2 n / 60$ | 52.1 m/s |
| Motor rating | 7.5 kW, three-phase |
| Rated current (400 V) | 15.2 A |
| Discharge cross-section | 900 × 437 mm |
| Mass | 175 kg |
| Sound pressure level $L_{pA}$ | 81 dB(A) at 1.5 m, free field |
| Drive | Direct, impeller mounted on motor shaft |
| Frequency converter | Invertek Optidrive VTC ODV-34110-IN (11 kW) |

The operating point of the fan depends on its characteristic and the resistance of the complete wind tunnel circuit. The latter is determined from the individual component pressure losses, while the installed fan performance is accounted for through a calibrated system-effect correction. The resulting operating point is computed with the [wind tunnel model](/theory/pressure-network) in the Technical Reference.
