#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
ACMOJ API Client Command Line Tool - C++ File Submission Version v2.2

Usage Examples:
1. Submit C++ source file:
   python3 acmoj_client.py --token ${ACMOJ_TOKEN} submit --problem-id ${ACMOJ_PROBLEM_ID} --language cpp --code-file .cpp/.hpp/.h
   The returned result contains submission_id information, please save it for subsequent status queries

2. Query submission status:
   python3 acmoj_client.py --token ${ACMOJ_TOKEN} status --submission-id <your_submission_id>
   Note: Evaluation takes time, it's recommended to wait 10 seconds before querying status
   For example, if the returned result shows "status": "compiling" or "status": "pending", 
   it means the evaluation is still in progress or queued, please check again later

3. Abort submission:
   python3 acmoj_client.py --token ${ACMOJ_TOKEN} abort --submission-id <your_submission_id>
   Abort the evaluation of the specified submission
"""

import requests
import json
import time
import argparse
import os
from typing import Dict, Any, Optional
from datetime import datetime


class ACMOJClient:
    def __init__(self, access_token: str):
        self.api_base = "https://acm.sjtu.edu.cn/OnlineJudge/api/v1"
        self.headers = {
            "Authorization": f"Bearer {access_token}",
            "Content-Type": "application/x-www-form-urlencoded",
            "User-Agent": "ACMOJ-Python-Client/2.2"
        }

        self.submission_log_file = '/workspace/submission_ids.log'
        

    def _make_request(self, method: str, endpoint: str, data: Dict[str, Any] = None, 
                     params: Dict[str, Any] = None) -> Optional[Dict]:
        url = f"{self.api_base}{endpoint}"
        try:
            if method.upper() == "GET":
                response = requests.get(url, headers=self.headers, params=params, timeout=10, proxies={"https": None, "http": None})
            elif method.upper() == "POST":
                response = requests.post(url, headers=self.headers, data=data, timeout=10, proxies={"https": None, "http": None})
            else:
                print(f"Unsupported HTTP method: {method}")
                return None

            if response.status_code == 204:
                return {"status": "success", "message": "Operation successful"}

            response.raise_for_status()
            
            if response.content:
                return response.json()
            else:
                return {"status": "success"}

        except requests.exceptions.RequestException as e:
            print(f"API Request failed: {e}")
            if 'response' in locals() and response:
                print(f"Response text: {response.text}")
            return None

    def _save_submission_id(self, submission_id):
        try:
            timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
            log_entry = {
                "timestamp": timestamp,
                "submission_id": submission_id
            }
            
            with open(self.submission_log_file, 'a') as f:
                f.write(json.dumps(log_entry) + '\n')
            
            print(f"✅ Submission ID {submission_id} saved to {self.submission_log_file}")
        except Exception as e:
            print(f"⚠️ Warning: Failed to save submission ID: {e}")

