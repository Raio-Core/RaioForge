#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct WallTakeoff {
    pub stud_count: u32,
    pub track_linear_feet: f32,
    pub sheets_4x12: u32,
    pub joint_compound_gallons: f32,
    pub screw_count: u32,
}

/// Computes commercial metal-stud & drywall takeoff for a wall run (in feet) at 16" or 24" OC.
#[no_mangle]
pub extern "C" fn rf_compute_wall_takeoff(length_ft: f32, height_ft: f32, oc_inches: u32, double_sided: bool) -> WallTakeoff {
    let length = length_ft.max(1.0);
    let height = height_ft.max(1.0);
    let spacing_ft = (oc_inches.max(12) as f32) / 12.0;
    let studs = (length / spacing_ft).ceil() as u32 + 2; // end & starter studs
    let area_one_side = length * height;
    let total_area = if double_sided { area_one_side * 2.0 } else { area_one_side };
    let raw_sheets = (total_area * 1.08 / 48.0).ceil() as u32; // 4x12ft sheets + 8% waste
    let compound_gal = (total_area * 0.0125 * 10.0).round() / 10.0;
    let screws = raw_sheets * 36;

    WallTakeoff {
        stud_count: studs,
        track_linear_feet: length * 2.0,
        sheets_4x12: raw_sheets,
        joint_compound_gallons: compound_gal,
        screw_count: screws,
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn computes_commercial_corridor_partition() {
        let res = rf_compute_wall_takeoff(32.0, 10.0, 16, true);
        assert_eq!(res.stud_count, 26);
        assert_eq!(res.sheets_4x12, 15);
        assert!(res.joint_compound_gallons >= 8.0);
    }
}
